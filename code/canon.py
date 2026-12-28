# Lleva cada diagrama (mate list + número de ciclos) a la forma canónica de censo_dfs: el mínimo lexicográfico
# de sus imágenes bajo rotaciones y reflexiones.  uso: python3 canon.py < lista > lista_canonica
import sys
for line in sys.stdin:
    v = list(map(int, line.split())); m = len(v) - 1; a = v[:m]
    best = None
    for s in (1, -1):
        for r in range(m):
            b = [0] * m
            for x in range(m):
                b[(s * x + r) % m] = (s * a[x] + r) % m
            if best is None or b < best: best = b
    print(' '.join(map(str, best)), v[m])
