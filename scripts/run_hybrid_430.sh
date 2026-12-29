#!/bin/sh
# Pasada híbrida n1=430, banda n<=499 (n>=500 ya excluido aparte). 500 tramos NR%500==i de c428.txt (596.466 diagramas).
cd "$(dirname "$0")"
echo "start $(date -u +%FT%TZ)" >> run.log
seq 0 499 | xargs -P 4 -I{} sh -c 'f=out/x.{}; [ -s $f.done ] && exit 0; mkdir out/claim.{} 2>/dev/null || exit 0; awk -v i={} "NR%500==i" c428.txt | timeout 43200 nice -n 10 bin/excl_hibrido 9 430 499 14 > $f.tmp 2>&1; rc=$?; if [ $rc -eq 0 ] && grep -q "^k=9.* read $(awk -v i={} "NR%500==i" c428.txt | wc -l) checked $(awk -v i={} "NR%500==i" c428.txt | wc -l) " $f.tmp; then mv $f.tmp $f.done; else echo "chunk {} rc=$rc" >> run.log; rm -f $f.tmp; rmdir out/claim.{}; fi'
echo "end $(date -u +%FT%TZ)" >> run.log
