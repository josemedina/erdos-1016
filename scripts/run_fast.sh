#!/bin/sh
# Exclusión de 9 cuerdas para n >= 640 (excl_rapido, nuestro; podas en codigo/podas.md). 500 tramos, 5 procesos.
cd "$(dirname "$0")"
echo "start $(date -u +%FT%TZ)" > run.log
seq 0 499 | xargs -P 2 -I{} sh -c 'f=out/x.{}; [ -s $f.done ] && exit 0; awk -v i={} "NR%500==i" c638.txt | timeout 43200 nice -n 15 bin/excl_rapido 9 640 > $f.tmp 2>&1; rc=$?; if [ $rc -eq 0 ] && grep -q "^k=9" $f.tmp; then mv $f.tmp $f.done; else echo "chunk {} rc=$rc" >> run.log; fi'
echo "end $(date -u +%FT%TZ)" >> run.log
