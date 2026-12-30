#!/usr/bin/env python3
import os
import select
import struct
import subprocess
import sys
import time

from mkflash import ADJ, BIOS

SECTOR = 512
GIB = (1 << 30) // SECTOR
DISK = 40 * GIB
PRIMARY = [(79, 2 * GIB), (77, 16 * GIB), (187, 2 * GIB)]
LOGICAL = [(78, 16 * GIB), (187, 1 * GIB), (187, 1 * GIB)]
DEVICES = ["hd0t79", "hd0t77", "hd0t187", "hd0t78", "hd0t187.1", "hd0t187.2"]


def entry(ptype, start, count):
    return struct.pack("<B3sB3sII", 0, b"\xfe\xff\xff", ptype, b"\xfe\xff\xff", start, count)


def table(entries):
    t = b"".join(entry(*e) for e in entries)
    return bytes(446) + t.ljust(64, b"\0") + b"\x55\xaa"


def write(f, lba, data):
    f.seek(lba * SECTOR)
    f.write(data)


def partition(path):
    with open(path, "wb") as f:
        f.truncate(DISK * SECTOR)
        primaries, lba = [], 63
        for ptype, size in PRIMARY:
            primaries.append((ptype, lba, size - 63))
            lba += size
        ext = lba
        primaries.append((5, ext, DISK - ext))
        write(f, 0, table(primaries))
        ebr = ext
        for i, (ptype, size) in enumerate(LOGICAL):
            entries = [(ptype, 63, size - 63)]
            if i + 1 < len(LOGICAL):
                nsize = LOGICAL[i + 1][1]
                entries.append((5, ebr + size - ext, nsize))
            write(f, ebr, table(entries))
            ebr += size


def wait(proc, out, needle, timeout):
    end = time.time() + timeout
    while needle not in out[0]:
        left = end - time.time()
        if left <= 0 or proc.poll() is not None:
            sys.exit(f"mkhdd: no {needle!r} on the console")
        r, _, _ = select.select([proc.stdout], [], [], left)
        if r:
            data = os.read(proc.stdout.fileno(), 4096)
            sys.stdout.buffer.write(data)
            sys.stdout.flush()
            out[0] += data


def bdaddr(flash):
    with open(flash, "rb") as f:
        f.seek(BIOS + ADJ + 24)
        return f.read(6).hex()


def first_boot(cmd, flash, disk):
    proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    out = [b""]
    try:
        wait(proc, out, b"# ", 300)
        script = ["waitfor /mnt/efs-persist 60", "mount -u /mnt/efs-persist"]
        if disk:
            script += ["waitfor /dev/hd0t187.2 60"] + [f"mkqnx6fs -q /dev/{d}" for d in DEVICES]
        script += ["/usr/bin/adb_prep.sh", "waitfor /mnt/efs-persist/oadb_simuCS.dbf 300", "sleep 5",
                   "slay -f PSSBSSProcess", f"echo {bdaddr(flash)} > /mnt/efs-persist/bdaddr.txt", "sleep 5",
                   "mount -ur /mnt/efs-persist"]
        script += ["echo mkhdd-done"]
        proc.stdin.write(("\n".join(script) + "\n").encode())
        proc.stdin.flush()
        wait(proc, out, b"\nmkhdd-done", 1200)
    finally:
        proc.kill()
        proc.wait()


def cn_check(log):
    lines = {line.strip() for line in log.splitlines()}
    for marker in (b'CN-PERSIST-WRITE', b'CN-PHONE-WRITE'):
        print('Readback:', marker.decode(), 'OK' if marker in lines else 'NOT CONFIRMED')
    rows = [line.split() for line in lines if line.startswith(b'-') and line.endswith(b'/addr_ul/oadb_simuCS.dbf')]
    if not any(len(row)>5 and row[4].isdigit() and int(row[4])>0 for row in rows):
        sys.exit('CN warmup failed: no nonempty database at configured /addr_ul path')
    if not {b'CN-PERSIST-WRITE', b'CN-PHONE-WRITE'} <= lines:
        sys.exit('CN warmup: write/read check inconclusive')


def cn_warmup(qemu, flash, path):
    # First pass can race HDD formatting. Let the guest create its own DB
    # on a fresh boot with the already formatted disposable virtual disk.
    secsi = os.path.splitext(flash)[0] + '.secsi'
    cmd = [qemu, '-M', 'mmi3g', '-drive', f'if=pflash,format=raw,file={flash}',
           '-global', f'mmi3g-pflash.secsi={secsi}',
           '-drive', 'if=ide,bus=0,unit=0,media=cdrom',
           '-drive', f'if=ide,bus=1,unit=1,format=raw,file={path}',
           '-display','none','-monitor','none','-serial','null','-serial','stdio',
           '-icount','shift=2,sleep=on']
    proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    out = [b'']
    try:
        wait(proc, out, b'# ', 300)
        script = ['waitfor /mnt/efs-persist 60', 'mount -u /mnt/efs-persist',
                  'waitfor /HBpersistence 60', '/usr/bin/adb_prep.sh',
                  'waitfor /addr_ul 60', 'waitfor /mnt/phonedb 60',
                  'ls -ld /addr_ul /HBpersistence /mnt/efs-persist /mnt/phonedb',
                  'ls -l /mnt/efs-extended/sss/general/', 'ls -l /mnt/sss/general/',
                  'ls -l /addr_ul/sss/general/', 'mount',
                  'echo CN-PERSIST-WRITE > /addr_ul/.cn-emu-test',
                  'cat /mnt/efs-persist/.cn-emu-test',
                  'echo CN-PHONE-WRITE > /mnt/phonedb/.cn-emu-test',
                  'cat /mnt/phonedb/.cn-emu-test', 'pidin ar',
                  'waitfor /addr_ul/oadb_simuCS.dbf 90', 'sleep 10',
                  'pidin ar', 'ls -l /mnt/phonedb/', 'sloginfo',
                  'slay -f PSSBSSProcess', 'sleep 5',
                  'mount -ur /mnt/efs-persist',
                  'ls -l /addr_ul/oadb_simuCS.dbf /HBpersistence/oadb_simuCS.dbf /mnt/efs-persist/oadb_simuCS.dbf',
                  'ls -ln /addr_ul/oadb_simuCS.dbf',
                  'echo cn-warmup-done']
        proc.stdin.write(('\n'.join(script)+'\n').encode())
        proc.stdin.flush()
        wait(proc,out,b'\ncn-warmup-done',900)
        cn_check(out[0])
    finally:
        proc.kill()
        proc.wait()


def format_partitions(qemu, ifs, flash, path):
    secsi = os.path.splitext(flash)[0] + ".secsi"
    first_boot([qemu, "-M", "mmi3g",
                "-drive", f"if=pflash,format=raw,file={flash}",
                "-global", f"mmi3g-pflash.secsi={secsi}",
                "-drive", f"if=ide,bus=1,unit=1,format=raw,file={path}",
                "-display", "none", "-monitor", "none", "-serial", "null", "-serial", "stdio",
                "-icount", "shift=2,sleep=on"], flash, True)


def basic(qemu, flash):
    secsi = os.path.splitext(flash)[0] + ".secsi"
    first_boot([qemu, "-M", "mmi3g-basic", "-drive", f"if=pflash,format=raw,file={flash}",
                "-global", f"mmi3g-pflash.secsi={secsi}",
                "-display", "none", "-monitor", "none", "-serial", "null", "-serial", "stdio",
                "-icount", "shift=2,sleep=on"], flash, False)


def copy_speech(qemu, ifs, flash, path, speech):
    cmd = [qemu, "-M", "mmi3g", "-kernel", ifs,
           "-drive", f"if=pflash,format=raw,file={flash}",
           "-drive", f"if=ide,bus=0,unit=0,media=cdrom,file={speech}",
           "-drive", f"if=ide,bus=1,unit=1,format=raw,file={path}",
           "-display", "none", "-monitor", "none", "-serial", "null", "-serial", "stdio",
           "-icount", "shift=2,sleep=on"]
    proc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    out = [b""]
    try:
        wait(proc, out, b"# ", 300)
        script = ["waitfor /mnt/sss/.boot 120", "waitfor /fs/cd0/tts 120", "mount -u /mnt/sss",
                  "cp -R /fs/cd0/tts /fs/cd0/recog /mnt/sss/", "mount -ur /mnt/sss", "echo mkhdd-done"]
        proc.stdin.write(("\n".join(script) + "\n").encode())
        proc.stdin.flush()
        wait(proc, out, b"\nmkhdd-done", 1200)
    finally:
        proc.kill()
        proc.wait()


def main():
    if sys.argv[1] == "--basic":
        basic(*sys.argv[2:4])
        return
    qemu, ifs, flash, path = sys.argv[1:5]
    partition(path + ".tmp")
    format_partitions(qemu, ifs, flash, path + ".tmp")
    if os.environ.get('CN_BT_WARMUP') == '1':
        cn_warmup(qemu, flash, path + '.tmp')
    if len(sys.argv) > 5:
        copy_speech(qemu, ifs, flash, path + ".tmp", sys.argv[5])
    os.rename(path + ".tmp", path)


if __name__ == "__main__":
    main()
