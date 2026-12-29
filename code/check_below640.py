# Checks the archived outputs of the runs below 640 against the input list, from the repository root:
#   python3 code/check_below640.py           (a few seconds; needs only the Python standard library)
#   python3 code/check_below640.py --tsv     (also rewrites data/below640/*.tsv from the archives)
#
# The input is data/c428.txt.xz: every 9-chord diagram (up to rotation and reflection) with at least 428 cycles.
# One line = 18 mate indices and the number of cycles. The lists used at higher thresholds are its filtered
# subsets (same order): cycles >= 498 for n1 = 500 and cycles >= 638 for n1 = 640 (= data/c638.txt.xz).
#
# What is checked, chunk by chunk, with NR counted from 1 as in awk:
# 1. n1 = 430, band n <= 499, excl_hibrido (500 chunks, NR % 500 == i of c428): the summary says
#    "k=9 n=430..499", diagrams = read = checked = lines of the chunk, 0 solutions, 0 open, wmax 14,
#    and input_sha256 = sha256 of the chunk's lines.
# 2. n1 = 430, band n <= 499, cruce (2000 chunks, NR % 2000 == i of c428): read = checked = lines of the chunk,
#    direct + inconclusive = checked, closed = inconclusive, 0 with a solution, 0 open, and the FNV-1a 64 hash
#    of the input printed by the program equals the hash of the chunk's lines.
# 3. n1 = 500 (no upper bound), on the list with cycles >= 498: excl_astra (10 chunks, NR % 10), comprueba
#    with witnesses up to length 8 (16 chunks, NR % 16) and corto with U = 8 (100 chunks, NR % 100):
#    diagrams per chunk = lines of the chunk, 0 solutions / 0 inconclusive.
# 4. The output files contain nothing but the summary line (a solution would be printed above it).
# It also checks that c428 filtered to cycles >= 638 is byte for byte data/c638.txt.xz.
import hashlib, lzma, re, sys, tarfile

ok = True
def fail(msg):
    global ok
    ok = False
    print('PROBLEM:', msg)

raw = lzma.open('data/c428.txt.xz').read()
L = raw.split(b'\n')
assert L[-1] == b''
L = L[:-1]
print(f'c428: {len(L)} diagrams, sha256 {hashlib.sha256(raw).hexdigest()}')
if len(L) != 596466 or len(set(L)) != len(L): fail('c428 size or duplicates')
cyc = [int(l.split()[-1]) for l in L]
if min(cyc) < 428 or any(len(l.split()) != 19 for l in L): fail('c428 format')
c498 = [l for l, c in zip(L, cyc) if c >= 498]
c638 = [l for l, c in zip(L, cyc) if c >= 638]
if b''.join(l + b'\n' for l in c638) != lzma.open('data/c638.txt.xz').read(): fail('c428 filtered to 638 != c638.txt')
print(f'cycles >= 498: {len(c498)} diagrams; cycles >= 638: {len(c638)} (= data/c638.txt.xz)')

def chunks(lst, P):
    T = [[] for _ in range(P)]
    for nr, l in enumerate(lst, 1):
        T[nr % P].append(l)
    return T

def fnv(lines):
    h = 1469598103934665603
    for l in lines:
        for c in l + b'\n':
            h = ((h ^ c) * 1099511628211) & (2**64 - 1)
    return h

def archive(path):
    out = {}
    with tarfile.open(path) as t:
        for m in t.getmembers():
            if m.isfile():
                out[m.name] = t.extractfile(m).read().decode()
    return out

rows = {}

# 1. hybrid, n1 = 430, band n <= 499
A = archive('data/below640/hybrid_430.tar.xz')
T = chunks(L, 500)
P = re.compile(r'k=9 n=430\.\.499 diagrams (\d+) solutions (\d+) open (\d+) nodes (\d+) \(largest (\d+)\) time ([\d.]+) '
               r'read (\d+) checked (\d+) wmax 14 input_sha256 ([0-9a-f]{64})\n')
tot = [0, 0, 0, 0, 0.0]
rows['hybrid_430'] = ['chunk\tdiagrams\tsolutions\topen\tnodes\tseconds\tinput_sha256\toutput_sha256']
if len(A) != 500: fail(f'hybrid: {len(A)} files')
for i in range(500):
    x = A.get(f'x.{i}.done')
    if x is None: fail(f'hybrid chunk {i} missing'); continue
    m = P.fullmatch(x)
    if not m: fail(f'hybrid chunk {i}: format or extra lines'); continue
    d, s, o, nodes, _, secs, rd, ck, h = m.groups()
    d, s, o, rd, ck = map(int, (d, s, o, rd, ck))
    n = len(T[i])
    if not (d == rd == ck == n and s == 0 and o == 0): fail(f'hybrid chunk {i}: counts')
    if h != hashlib.sha256(b''.join(l + b'\n' for l in T[i])).hexdigest(): fail(f'hybrid chunk {i}: input hash')
    tot[0] += d; tot[1] += s; tot[2] += o; tot[3] += int(nodes); tot[4] += float(secs)
    rows['hybrid_430'].append(f'{i}\t{d}\t{s}\t{o}\t{nodes}\t{secs}\t{h}\t{hashlib.sha256(x.encode()).hexdigest()}')
print(f'hybrid n=430..499: {tot[0]} diagrams, {tot[1]} solutions, {tot[2]} open, {tot[3]} nodes, {tot[4]/3600:.1f} h')
if tot[0] != len(L): fail('hybrid total')

# 2. cross check, n1 = 430, band n <= 499
A = archive('data/below640/cross_430.tar.xz')
T = chunks(L, 2000)
P = re.compile(r'cruce k=9 n=430\.\.499 U=11 leidos (\d+) revisados (\d+) excluidos_directos (\d+) inconclusos (\d+) '
               r'cerrados (\d+) con_solucion (\d+) abiertos (\d+) \| ramas (\d+) nodos1 (\d+) nodos2 (\d+) max (\d+) '
               r'\| entrada_fnv64 ([0-9a-f]{16}) cpu ([\d.]+)\n')
tot = [0] * 7 + [0.0]
rows['cross_430'] = ['chunk\tread\tchecked\tdirect\tinconclusive\tclosed\twith_solution\topen\tcpu_seconds\tinput_fnv64\toutput_sha256']
if len(A) != 2000: fail(f'cross: {len(A)} files')
for i in range(2000):
    x = A.get(f'x.{i}.done')
    if x is None: fail(f'cross chunk {i} missing'); continue
    m = P.fullmatch(x)
    if not m: fail(f'cross chunk {i}: format or extra lines'); continue
    v = list(map(int, m.groups()[:7]))
    n = len(T[i])
    if not (v[0] == v[1] == n and v[2] + v[3] == v[1] and v[4] == v[3] and v[5] == v[6] == 0): fail(f'cross chunk {i}: counts')
    if int(m[12], 16) != fnv(T[i]): fail(f'cross chunk {i}: input hash')
    tot = [a + b for a, b in zip(tot, v + [float(m[13])])]
    rows['cross_430'].append('\t'.join([str(i)] + [str(a) for a in v] + [m[13], m[12], hashlib.sha256(x.encode()).hexdigest()]))
print(f'cross n=430..499: {tot[0]} read, {tot[1]} checked, {tot[2]} excluded directly, {tot[3]} inconclusive, '
      f'{tot[4]} closed, {tot[5]} with a solution, {tot[6]} open, {tot[7]/3600:.1f} h CPU')
if tot[0] != len(L): fail('cross total')

# 3. n1 = 500, list with cycles >= 498
A = archive('data/below640/n500.tar.xz')
for name, Pn, pat in (
        ('astra', 10, r'k=9 n=500\.\.0 diagrams (\d+) solutions 0 open 0 nodes \d+ \(largest \d+\) time [\d.]+\n'),
        ('comprueba', 16, r'diagramas (\d+) excluidos (\d+) inconclusos 0\n'),
        ('corto', 100, r'corto k=9 n1=500 U=8 diagramas (\d+) inconclusos 0 recuento-mal 0 nodos \d+ \(max \d+\) t [\d.]+\n')):
    T = chunks(c498, Pn)
    tot = 0
    files = [k for k in A if k.startswith(name + '/')]
    if len(files) != Pn: fail(f'{name}: {len(files)} files')
    for i in range(Pn):
        x = A.get(f'{name}/part.{i}.out')
        m = re.fullmatch(pat, x or '')
        if not m: fail(f'{name} chunk {i}: missing, format, solution or inconclusive'); continue
        if any(int(g) != len(T[i]) for g in m.groups()): fail(f'{name} chunk {i}: counts')
        tot += int(m[1])
    print(f'n1=500 {name}: {tot} diagrams excluded in {Pn} chunks')
    if tot != len(c498): fail(f'{name} total')

if '--tsv' in sys.argv:
    for k, r in rows.items():
        open(f'data/below640/{k}.tsv', 'w').write('\n'.join(r) + '\n')
else:
    for k, r in rows.items():
        if open(f'data/below640/{k}.tsv').read() != '\n'.join(r) + '\n': fail(f'data/below640/{k}.tsv differs from the archive')
print('OK: no 9-chord pancyclic graph for 430 <= n <= 499 (two programs) nor for n >= 500 (three programs)' if ok else 'FAILED')
sys.exit(0 if ok else 1)
