# Checks the archived outputs of both passes against the input list, from the repository root:
#   python3 code/check_chunks.py
# For each pass and each chunk i (lines NR % 500 == i of data/c638.txt):
#   the output x.i.done exists, reports exactly the expected number of diagrams, 0 solutions, no SOLUTION line,
#   and its sha256 and node count match data/chunks_<pass>.tsv. Both passes must agree on the diagrams per chunk.
import hashlib, io, lzma, re, sys, tarfile

TR = 500
lines = [l for l in lzma.open('data/c638.txt.xz', 'rt').read().split('\n') if l.strip()]
expected = [0] * TR
for nr, _ in enumerate(lines, 1):
    expected[nr % TR] += 1
ok = True
per_pass = {}
for name in ('reference', 'fast'):
    tsv = {}
    for row in open(f'data/chunks_{name}.tsv').read().split('\n')[1:]:
        if row.strip():
            c, d, s, nodes, secs, h = row.split('\t')
            tsv[int(c)] = (int(d), int(s), int(nodes), h)
    outs = {}
    with tarfile.open(f'data/pass_{name}.tar.xz') as t:
        for m in t.getmembers():
            mm = re.fullmatch(r'x\.(\d+)\.done', m.name)
            if mm:
                outs[int(mm.group(1))] = t.extractfile(m).read()
    bad = []
    total_d = total_n = 0
    for i in range(TR):
        b = outs.get(i)
        if b is None: bad.append((i, 'missing')); continue
        txt = b.decode()
        m = re.search(r'^k=9 n=640\.\.0 diagrams (\d+) solutions (\d+) open (\d+) nodes (\d+)', txt, re.M)
        if not m: bad.append((i, 'no summary')); continue
        d, s, o, nodes = map(int, m.groups())
        h = hashlib.sha256(b).hexdigest()
        if d != expected[i] or s or o or 'SOLUTION' in txt: bad.append((i, 'content'))
        if tsv.get(i) != (d, s, nodes, h): bad.append((i, 'tsv mismatch'))
        total_d += d; total_n += nodes
    per_pass[name] = {i: tsv[i][0] for i in tsv}
    print(f'{name}: {len(outs)} outputs, {total_d} diagrams, {total_n} nodes, problems: {bad or "none"}')
    ok &= not bad and total_d == len(lines)
diff = [i for i in range(TR) if per_pass['reference'].get(i) != per_pass['fast'].get(i)]
print('chunks where the passes differ in diagrams:', diff or 'none')
ok &= not diff
print('OK' if ok else 'FAILED')
sys.exit(0 if ok else 1)
