#!/bin/sh
# Helper for another machine: takes chunks from 499 downwards while run.sh goes upwards.
# Uso: ayuda.sh <nombre> <procesos> <comando remoto>
# run.sh hace los tramos 0..499 en orden y salta los que ya tienen out/x.N.done.
# Cada ayudante va del 499 hacia abajo; reserva cada tramo con mkdir out/claim.N (atómico),
# así varios ayudantes no se pisan. Para al llegar a 3 tramos del .tmp más alto de run.sh.
# Resultado en out/x.N.done, con el mismo formato que run.sh. Registro: ayuda_<nombre>.log
# (stop with your process manager)
cd "$(dirname "$0")"
name=$1; P=$2; CMD=$3
export name CMD
echo "start $(date -u +%FT%TZ) P=$P" >> ayuda_$name.log
seq 499 -1 0 | xargs -P "$P" -I{} sh -c '
  f=out/x.{}
  [ -s $f.done ] && exit 0
  [ -e $f.jtmp ] && exit 0
  front=$(ls out | sed -n "s/^x\.\([0-9]*\)\.tmp$/\1/p" | sort -n | tail -1)
  [ -n "$front" ] && [ {} -le $((front + 3)) ] && exit 255
  mkdir out/claim.{} 2>/dev/null || exit 0
  t0=$(date +%s)
  awk -v i={} "NR%500==i" c638.txt | timeout 43200 $CMD > $f.$name.tmp 2>&1
  rc=$?
  if [ $rc -eq 0 ] && grep -q "^k=9" $f.$name.tmp && [ ! -s $f.done ]; then mv $f.$name.tmp $f.done; echo "chunk {} ok $(( $(date +%s) - t0 ))s $(date -u +%FT%TZ)" >> ayuda_$name.log
  else echo "chunk {} rc=$rc" >> ayuda_$name.log; rm -f $f.$name.tmp; rmdir out/claim.{}; fi'
echo "end $(date -u +%FT%TZ)" >> ayuda_$name.log
