#!/bin/sh
# Progreso: tramos terminados, diagramas, nodos, CPU, soluciones.
cd "$(dirname "$0")"
cat out/*.done 2>/dev/null | awk -v t0="$(head -1 run.log | cut -d' ' -f2)" '/^k=/{c++;d+=$4;s+=$6;nd+=$10;cpu+=$NF} /SOLUTION/{print} END{printf "%s tramos %d/500 diagramas %d/102586 soluciones %d nodos %d cpu %.0f s\n", strftime("%FT%TZ",systime(),1), c,d,s,nd,cpu}'
grep -c rc= run.log | sed 's/^/tramos fallidos: /'
