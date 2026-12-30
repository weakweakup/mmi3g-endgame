"""Isolated QEMU probe. Only synthetic phone data and reference tones."""
import math, os, pathlib, re, socket, subprocess as sp, sys, time, wave, array
from contextlib import ExitStack
P = pathlib.Path
base = P('out/cn-bt/emu')
out = base/'probe'
wav = base/'capture'

def detect(path):
    with wave.open(str(path) if isinstance(path, P) else path,'rb') as w:
        if w.getsampwidth()!=2: return set()
        rate, ch = w.getframerate(), w.getnchannels()
        n = rate//10
        found = set()
        for _ in range(min(900,w.getnframes()//n)):
            buf = array.array('h',w.readframes(n))[::ch]
            power = sum(x*x for x in buf)
            if len(buf)!=n or power < 100*n: continue
            for hz in (440,660):
                c=2*math.cos(2*math.pi*hz/rate)
                a=b=0
                for x in buf: a,b=x+c*a-b,a
                if 2*(a*a+b*b-c*a*b) > .65*n*power: found.add(hz)
    return found

def probe():
    out.mkdir(exist_ok=True); wav.mkdir(exist_ok=True)
    q=['.cache/qemu-mmi3g/bin/qemu-system-sh4','-M','mmi3g','-drive',f'if=pflash,format=raw,file={base}/flash.bin','-global',f'mmi3g-pflash.secsi={base}/flash.secsi','-drive','if=ide,bus=0,unit=0,media=cdrom','-drive',f'if=ide,bus=1,unit=1,format=raw,file={base}/hdd.img','-display','none','-serial','null','-serial','stdio','-monitor','unix:/tmp/cnmon,server,nowait','-icount','shift=2,sleep=on','-global',f'mmi3g-fpga.audio-dir={wav.resolve()}']
    for dev in ('serfpga1','btpcm','ioc'): q+=['-chardev',f'socket,id={dev},path=/tmp/cn{dev},server=on,wait=off']
    py=sys.executable
    ctl=[py,'emu/btphone.py','-c','/tmp/cnctl']
    def phone(*args):
        return sp.check_output(ctl+list(args),text=True,timeout=12).strip()
    def keys(*args):
        sp.run([py,'emu/ioc-key.py','-s','/tmp/cnioc','-m','/tmp/cnmon',*args],check=True,timeout=200)
    def shot(name,*args):
        keys(*args,'wait:3','shot:'+str(out/(name+'.ppm')))
        state=phone('state'); print(name,state,flush=True)
        with (out/'states.txt').open('a') as log: print(name,state,file=log)
        return state
    def stop(p):
        if p.poll() is None:
            p.terminate()
            try: p.wait(10)
            except sp.TimeoutExpired: p.kill(); p.wait()
    with ExitStack() as stack:
        def start(cmd,log,**kw):
            f=stack.enter_context((out/log).open('wb'))
            p=sp.Popen(cmd,stdout=f,stderr=sp.STDOUT,**kw);stack.callback(stop,p);return p
        vm=start(q,'serial.log',stdin=sp.PIPE)
        sim="import btphone as b; b.TRACKS=[('春日试音','测试歌手','中文专辑',440.0),('第二曲','测试歌手','中文专辑',660.0)]; b.main()"
        sim=sim.replace('b.main()', '''
import inspect
for cls in list(vars(b).values()):
    if inspect.isclass(cls) and 'inquiry_result' in vars(cls):
        original=cls.inquiry_result
        def traced(self, original=original):
            if self.phone.visible: print('probe: inquiry response to car')
            return original(self)
        cls.inquiry_result=traced
b.main()''')
        start([py,'-u','-c',sim,'-s','/tmp/cnserfpga1','-c','/tmp/cnctl','--pcm','/tmp/cnbtpcm','--no-stdin','--pin','0000'], 'phone.log',env={**os.environ,'PYTHONPATH':str(P('emu').resolve()),'PATH':'/nonexistent','PYTHONUTF8':'1'})
        time.sleep(185)
        def diag():
            vm.stdin.write(b'\nls -l /HBpersistence/oadb_simuCS.dbf\nls -l /addr_ul/oadb_simuCS.dbf\nls -l /mnt/sss/general/\npidin ar\nsloginfo\n');vm.stdin.flush()
        diag();phone('visible','on');shot('01-tel','tel');shot('02-discovery','push','wait:8')
        phone('pair');st=shot('03-pair','wait:5')
        if 'paired True' not in st and 'scan 0\n' not in st:
            st=shot('04-pin','push','wait:3','push','push','push','push','turn:-1','push','wait:10')
        linked=bool(re.search(r'paired True link \d+',st))
        if linked: phone('a2dp');phone('play')
        shot('05-media','media','wait:5');st=shot('06-sources','sk-ne')
        if linked:
            shot('07-selection','turn:-8');shot('08-track','push','wait:6')
            for name,key in [('09-next','next'),('10-prev','prev'),('11-pause','volume-push'),('12-resume','volume-push')]: shot(name,key,'wait:3')
        diag();time.sleep(4)
        with socket.socket(socket.AF_UNIX) as mon:
            mon.connect('/tmp/cnmon');mon.sendall(b'quit\n');vm.wait(15)
    log=(out/'phone.log').read_text(errors='replace'); serial=(out/'serial.log').read_text(errors='replace');states=(out/'states.txt').read_text()
    tones=set()
    for file in wav.glob('amp-sink6-*.wav'):
        tones.update(detect(file))
    checks={'paired_link':linked,'streaming':'a2dp streaming' in states,'SBC_source':'SBC frames' in log,'sink6_tones':tones=={440,660},'metadata_requested':'car reads track info' in log,'SAM_clean':'ERROR running SAM' not in serial}
    checks['database_after_reboot']=bool(re.search(r'(?m)^-\S+\s+\d+\s+\S+\s+\S+\s+[1-9]\d*\s+.*?/addr_ul/oadb_simuCS\.dbf',serial))
    checks['pss_running']=bool(re.search(r'(?m)^\s*\d+\s+(?:\S*/)?PSSBSSProcess\s',serial))
    checks['inquiry_response']='probe: inquiry response to car' in log
    for key in ['PLAY','PAUSE','FORWARD','BACKWARD']:checks[key]='car presses '+key in log
    result=str(checks)+'\nDetected test tones: '+str(sorted(tones))+'\nDiscovery, source selection and Chinese UI require screenshot review.\n'
    print(result);(out/'result.txt').write_text(result)
    if not all(checks.values()):sys.exit('Incomplete Bluetooth evidence; inspect probe artifacts')

if __name__=='__main__':probe()
