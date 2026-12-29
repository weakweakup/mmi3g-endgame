#!/bin/ksh

if test -a /HBpersistence/mme_early ; then
    /usr/bin/srv-starter-ClientQNX -p 7 -e > /tmp/mme_early.log 2>&1 &
fi

if test -a /HBpersistence/aa_bootlog ; then
    (
        sleep 5
        sloginfo > /tmp/boot-slog-1.txt 2>&1
        sleep 40
        sloginfo > /tmp/boot-slog-2.txt 2>&1
    ) &
fi

CFG=/mnt/efs-system/etc/pss_aac.cfg
if test -a /HBpersistence/a2dp_sbc || ! test -a $CFG ; then
    CFG=/mnt/efs-system/etc/pss.cfg
fi
if test -a /HBpersistence/pss_monitor && test -a ${CFG%.cfg}_mon.cfg ; then
    CFG=${CFG%.cfg}_mon.cfg
fi
if test -a $CFG ; then 
    /usr/bin/PSSBSSProcess -f $CFG &
else
    /usr/bin/PSSBSSProcess -f /mnt/sss/general/pss.cfg &
fi
