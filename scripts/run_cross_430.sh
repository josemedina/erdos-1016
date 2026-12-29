#!/bin/sh
# Uso: reparte.sh <nombre> <procesos> <asc|desc> <comando>   — cruce independiente n1=430, banda n<=499, 2000 tramos NR%2000==i de c428.txt.
# Reclamación por mkdir (nadie repite un tramo). Un tramo solo cuenta si «leidos = revisados = líneas del tramo» y «abiertos 0».
cd "$(dirname "$0")"
name=$1; P=$2; ord=$3; CMD=$4; export name CMD
echo "start $(date -u +%FT%TZ) P=$P" >> reparte_$name.log
if [ "$ord" = asc ]; then seq 0 1999; else seq 1999 -1 0; fi | xargs -P "$P" -I{} sh -c '
  f=out/x.{}
  [ -s $f.done ] && exit 0
  [ -e stop_$name ] && exit 255
  mkdir out/claim.{} 2>/dev/null || exit 0
  t0=$(date +%s)
  awk -v i={} "NR%2000==i" c428.txt > $f.$name.in
  e=$(wc -l < $f.$name.in)
  timeout 21600 $CMD < $f.$name.in > $f.$name.tmp 2>&1; rc=$?
  if [ $rc -eq 0 ] && tail -1 $f.$name.tmp | grep -q "^cruce k=9 n=430..499 U=11 leidos $e revisados $e .* abiertos 0 " && [ ! -s $f.done ]; then
    mv $f.$name.tmp $f.done; echo "chunk {} ok $(( $(date +%s) - t0 ))s" >> reparte_$name.log
  else echo "chunk {} rc=$rc $(tail -1 $f.$name.tmp | head -c 100)" >> reparte_$name.log; rm -f $f.$name.tmp; rmdir out/claim.{}; fi
  rm -f $f.$name.in'
echo "end $(date -u +%FT%TZ)" >> reparte_$name.log
