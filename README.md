# Erdős problem #1016: h(n) = 10 for 430 ≤ n ≤ 667

h(n) is the least number of chords that make the cycle C_n pancyclic, that is, that give a cycle of every length
3, …, n. Equivalently, m(n) = n + h(n) is the fewest edges of a pancyclic graph on n vertices (OEIS A105206).

## Result

**No graph C_n + 9 chords is pancyclic for any n ≥ 430** (computer proof). Fewer chords cannot work either, since
adding a chord keeps a graph pancyclic.

The chords {0,6} {1,4} {4,199} {5,7} {7,32} {32,81} {33,88} {88,101} {101,198} {198,391} make C_n pancyclic for
393 ≤ n ≤ 779 (D. Seijo, below). Together these give

> **h(n) = 10, i.e. m(n) = n + 10, for every 430 ≤ n ≤ 667.**

h(n) = 10 for 668 ≤ n ≤ 779 was already known (Seijo). After this, h(n) is still 9 or 10 only for **398 ≤ n ≤ 429**.

| Range of n | Programs that find no 9-chord graph | Added in |
|---|---|---|
| n ≥ 640 | Seijo's `excl.cpp` and `excl2.cpp`, our `excl_rapido.cpp` | v1.0 (28 Dec 2026) |
| n ≥ 500 | `excl_astra.cpp`, `comprueba.cpp` (criterion: witnesses of lengths 3–8), `corto.cpp` | v2.0 (29 Dec 2026) |
| 430 ≤ n ≤ 499 | `excl_hibrido.cpp` and `cruce.cpp`, each run with the explicit band n ≤ 499 | v2.0 (29 Dec 2026) |

Each run covers every n of its range at once. None of these programs has a node or time limit: a run either finishes
the search or fails, so "0 open" in their summaries only records that it finished. The ranges overlap, so every n ≥ 430 is covered by at least two
programs, and every n ≥ 500 by at least three.

Version 1.0 of this repository (release v1.0) proved the range 640 ≤ n ≤ 667; its result is unchanged and is summarised
below, in the sections marked "n ≥ 640".

## What was known

- N. Hongthawee, github.com/opalInwza007x/erdos1016-pancyclic: h(n) = 9 for 207 ≤ n ≤ 397, and 8 chords never
  suffice for n ≥ 207.
- D. Seijo, github.com/palmentropyc/erdos-1016 (commit 2f1ef0c):
  - the 10-chord construction above;
  - no 9-chord graph for n ≥ 668, checked with two programs of his (`excl.cpp` and `excl2.cpp`);
  - so h(n) = 10 for 668 ≤ n ≤ 779, and h(n) = 11 for 1302 ≤ n ≤ 1412.

  Verdict VERIFIED on erdosproblemaday.com (27 Dec 2026).
- KNT, github.com/JWKNT/erdos1016: ⌈log₂(n/96)⌉ + log* n ≤ h(n) ≤ ⌈log₂(n/8)⌉ + log* n for all n.
- Our v1.0 (submitted 28 Dec 2026, verdict PARTIAL): h(n) = 10 for 640 ≤ n ≤ 667.

On 29 Dec 2026 we found no newer result below 640 in those three repositories or among the submissions for #1016 on
erdosproblemaday.com.

## Method

Seijo's reduction (his `PROOF.md`):
- A graph C_n + k chords becomes a chord diagram with free arc lengths.
- Each cycle is a linear form in the arcs.
- A search over the arcs, with counting tests on short lengths and short deficits, covers every n ≥ n1 in one go.

**Input.** There are 966,156 nine-chord diagrams up to rotation and reflection. A diagram with fewer than n − 2
cycles cannot carry a pancyclic graph on n vertices. `data/c428.txt.xz` lists the **596,466** diagrams with at least
428 cycles (needed for n ≥ 430); the lists for n ≥ 500 (cycles ≥ 498: 404,446 diagrams) and for n ≥ 640
(cycles ≥ 638: 102,586 diagrams, `data/c638.txt.xz`) are its filtered subsets, in the same order.

**What is new below 640: grouping forms.** Fix the zero arcs and some positive arcs. Two cycles that use the same free
arcs and already have the same constant have the same length in every completion. So if fewer than n1 − 2 distinct
(free arcs, constant) pairs remain, the branch is dead, and fixing more arcs can only merge pairs. The programs
enumerate the sets of zero arcs and, for each one, require cycles of the short lengths 3, 4, … ("witnesses"); after
fixing their arcs, the count of distinct pairs collapses. `METHOD_BELOW640.md` states and proves this, and explains
how each program uses it.

**n ≥ 500 (three programs).**
1. `code/excl_astra.cpp`: zero sets, witnesses of lengths 3–6 with the grouping bound, then a complete search for each
   zero set that survives (as in Seijo's method). Result at n1 = 500: **0 solutions, 0 open** in the 404,446
   diagrams (968,742,056 nodes).
2. `code/comprueba.cpp`, written separately: a criterion only. For each zero set it requires witnesses of every length
   3–8; it **excludes all 404,446 diagrams**, none inconclusive. It needs no general search.
3. `code/corto.cpp`, written for the validation, does not enumerate zero sets: it picks witnesses of lengths 3–8 with
   arcs ≥ 0. It also **excludes all 404,446 diagrams**, none inconclusive.

**430 ≤ n ≤ 499 (two programs, band n ≤ 499).**
1. `code/excl_hibrido.cpp` is `excl_astra.cpp` with witnesses up to length 14 (128-bit masks), a cut of whole subtrees
   of zero sets, and an explicit upper bound n ≤ n2. Run as `excl_hibrido 9 430 499 14` on 500 chunks
   (lines NR % 500 == i of `c428.txt`). Result: **0 solutions, 0 open** in the 596,466 diagrams (63,012,841,974 nodes).
2. `code/cruce.cpp`, written for the validation, shares no code with `excl_astra`, `comprueba` or `excl_hibrido` (its
   first phase follows `corto`). Phase 1 picks witnesses of
   lengths 3–11 (as `corto`); every branch that survives is closed by a complete search with only three prunings
   (grouping bound, Hall prefix counts, n ≤ 499). Run as `cruce 9 430 499 11` on 2,000 chunks (NR % 2000 == i).
   Result: 596,466 diagrams read and checked; 508,539 excluded in phase 1, the other 87,927 closed in phase 2;
   **0 with a solution, 0 open**.

Both band programs print a hash of their input (`excl_hibrido`: sha256; `cruce`: FNV-1a 64), and every chunk's hash
was recomputed from `c428.txt`, so each output belongs to the right chunk.

## Checks

### Below 640 (v2.0)

- **Archived outputs.** `python3 code/check_below640.py` (about 3 seconds) rechecks every chunk of both band passes
  and of the three n ≥ 500 runs against `data/c428.txt.xz`: number of diagrams, 0 solutions, 0 open or inconclusive,
  and nothing but the summary line in each archived output; for the two band passes, also the input hash (the
  n ≥ 500 programs do not print one). For `comprueba` only the final summary line was kept (its per-diagram lines
  were discarded). It also checks that `c428.txt` filtered to 638 cycles
  is byte for byte `data/c638.txt.xz`.
- **Input list, two programs.** `c428.txt` was made with Seijo's `census.cpp` (`census 9 428`; not redistributed,
  hash in `HASHES_EXTERNAL.txt`). Our `code/censo_dfs.cpp` + `code/canon.py` (own enumeration, own canonical form,
  cycles counted by depth-first search) give the same 596,466 lines, byte for byte. At 498 cycles a third count over
  all 34,459,425 labelled matchings (no canonical forms) gives exactly the orbit sizes of the 404,446 diagrams, for
  each of the 270 cycle counts.
- **Positive controls from the root.** On the 15 diagrams that carry Hongthawee's 9-chord graphs at n = 397,
  `excl_hibrido 9 397 397 12` finds a solution in **all 15**, and all 15 are pancyclic when checked directly by
  depth-first search on the graph (rerun from this repository's sources on 29 Dec 2026, 45 s). `cruce 9 397 397 11`
  also finds a solution in all 15 (rerun the same day, 250 s), and so does `excl_astra`. Seijo's 10-chord graph is found at n1 = 779 by `excl_hibrido` (4 of 4
  diagrams tried) and `excl_astra` (7 of 8; the eighth was stopped at 200 s). `comprueba` excludes none of the
  diagrams that have a solution (Hongthawee's at n1 = 201, 300, 397; 40 eight-chord ones at 206; 54 six-chord ones
  at 64).
- **Complete solution lists.** With every solution listed (ALL=1), `excl_hibrido` gives the same list as Seijo's
  `excl.cpp` or as a plain reference search for k = 2, 3, 4 (n1 = 20, 24), 5 (n1 = 30 [606,821 solutions], 37, 40),
  6 (n1 = 64, all 554 diagrams) and 7 (n1 = 114, the 35 diagrams that have solutions: 84,590), and also with a band (k = 5, 30 ≤ n ≤ 32;
  k = 7, 114 ≤ n ≤ 115). `cruce` does the same for k = 4, 5 (with and without a band) and k = 6 on 18 diagrams.
- **Fuzzing with known solutions.** Each pruning, filter and branch was tested on instances with a known solution
  (real ones for k = 8, 9, 10 and planted ones for k = 6–10, including k = 9 with n from 430 to 520 and almost no
  slack): 1,953 instances for `excl_hibrido` (k = 6–10), 2,816 for `cruce` (k = 6–9, mostly k = 6; only 39 at
  k = 9), 1,054 for `excl_astra`/`comprueba` (k = 7–10; `comprueba` up to 9). Some searches hit a node limit;
  **no solution was lost** in those that finished, and no n outside the band was reported. A check of the grouping count against an exact
  set-based count agreed on 1.5 million cases.
- **Broken rules are caught.** Rules broken on purpose were detected: 17 of 18 for `excl_hibrido`, 16 of 18 for
  `cruce`, 13 of 13 for `excl_astra`/`comprueba`. The undetected ones only weaken a filter or remove a redundant test,
  so they cannot lose solutions.
- **Reruns.** The binaries rebuilt from `code/` are byte-identical to the production ones (sha256 in
  `HASHES_EXTERNAL.txt`; the three n ≥ 500 binaries use `-march=native`, so they only reproduce on the same CPU
  model), and on 29 Dec 2026 chunk 0 of both band passes was rerun from this repository: same nodes
  and same counts as the archived outputs. Earlier, a referee reran three chunks of `excl_hibrido` with the same
  node counts, and `excl_hibrido` without the band, at n1 = 500, found 0 solutions in the 404,446 diagrams.

### n ≥ 640 (v1.0)

- **Two passes over the 102,586 diagrams**, 500 chunks each: Seijo's `excl.cpp` unchanged (0 solutions,
  38,159,518,814 nodes; before the run it reproduced exactly the published node counts of two of his chunks at
  n1 = 668), and our `code/excl_rapido.cpp` (0 solutions, 8,486,250,546 nodes). `excl_rapido` uses the same
  reduction, final check, Hall tests and branching choice as `excl.cpp`, plus five extra pruning rules proved in
  `PRUNING.md` (its Spanish comments call that file `podas.md`). The two passes agree chunk by chunk:
  `python3 code/check_chunks.py`.
- **The extra rules do not over-prune (tested).** With every solution listed, `excl_rapido` and `excl.cpp` give
  identical lists for (k, n1) = (4, 20), (4, 24), (5, 30) [606,821 solutions], (5, 37) and (5, 40). At k = 9,
  n1 = 668, it finds no solution in the same 58,826 diagrams. On 150 random diagrams at n1 = 640 it visits exactly
  the same number of nodes (7,830,456) as an implementation of the same rules by Gemini 4 Neon, which proposed them
  (this shows the implementations agree, not that the rules are sound). Before v1.0 a referee ran the pruning test
  on about 1.15 million search states that contain a known solution (k = 4, 5, 9, 10): none was pruned, and two
  deliberately broken rules were caught.
- **Seijo's `excl2.cpp` at n1 = 640** (added after the v1.0 submission): it enumerates the matchings itself, searches
  102,586 diagrams and finds no solution. See `data/excl2/`.

## Limits

- **Everything rests on Seijo's reduction** from graphs to chord diagrams. Every program here uses it; an error in it
  would affect them all.
- **All programs below 640 use the grouping lemma.** It has a two-line proof (`METHOD_BELOW640.md`, section 2), but it
  is common to them. `excl_hibrido` is derived from `excl_astra`, so in 430 ≤ n ≤ 499 the independent second
  program is `cruce`; `corto` and `cruce` were written by the validator, who had read the other programs; they share no code with
  them and use a different search (no enumeration of zero sets).
- **No formal certificate and no human review.** The programs, their proofs and their validation were written by AI
  models (see "AI use"); the proofs are by hand, not machine-checked.
- **No full positive control at k = 9.** We did not run a complete search over the whole list at an n where 9-chord
  graphs exist (such as n = 397) and recover every known solution. The positive controls at k = 9 are the 15 diagrams
  of Hongthawee's graphs, searched from the root, plus the fuzzing above.
- **398 ≤ n ≤ 429 remain open.** The cost grows quickly as n1 goes down: the cross check took 118.7 h at n1 = 430,
  while a sample at n1 = 450 projected about 17 h.

## Reproduce

```sh
xz -dk data/c428.txt.xz                     # 596,466 diagrams: 18 mate indices and the number of cycles
python3 code/check_below640.py              # checks the archived outputs below 640 (about 3 s)
python3 code/check_chunks.py                # checks the archived outputs of v1.0 (n >= 640)

c++ -O3 -march=native -std=c++17 -o excl_rapido code/excl_rapido.cpp       # v1.0, n >= 640
xz -dk data/c638.txt.xz
awk 'NR%500==0' c638.txt | ./excl_rapido 9 640            # chunk 0 of 500; repeat for 0..499

g++ -std=c++20 -Wall -Wextra -Werror -O3 -march=x86-64-v2 -o excl_hibrido code/excl_hibrido.cpp
g++ -std=c++17 -O3 -march=x86-64-v2 -static -o cruce code/cruce.cpp
awk 'NR%500==0'  c428.txt | ./excl_hibrido 9 430 499 14   # chunk 0 of 500, about 2 min; repeat for 0..499
awk 'NR%2000==0' c428.txt | ./cruce 9 430 499 11          # chunk 0 of 2000, about 2 min; repeat for 0..1999

awk '$NF>=498' c428.txt > c498.txt                        # the list for n >= 500
g++ -std=c++20 -O3 -march=native -o excl_astra code/excl_astra.cpp
g++ -std=c++17 -O3 -march=native -o comprueba code/comprueba.cpp
g++ -std=c++17 -O3 -march=native -o corto code/corto.cpp
./excl_astra 9 500 < c498.txt                             # about 7 min
./comprueba 9 500 8 < c498.txt                            # about 20 min
awk 'NR%100==0' c498.txt | ./corto 9 500 8                # chunk 0 of 100, about 75 s; repeat for 0..99
```

The two band commands above build binaries identical to the production ones (sha256 in `HASHES_EXTERNAL.txt`) with
g++ 14.2 on x86-64 Linux; the n ≥ 500 commands do too, but only on the same CPU model (`-march=native`). The n ≥ 500 runs were split as in `data/below640/n500.tar.xz` (`excl_astra` in 10 chunks
NR % 10, `comprueba` in 16 chunks NR % 16, `corto` in 100 chunks NR % 100, all over `c498.txt`).

Files:
- `code/`: the programs (comments in Spanish) and the checking scripts. `excl_astra.cpp` and `excl_hibrido.cpp`
  refer to a Spanish `podas.md` and to a working path; their content is in `METHOD_BELOW640.md`, sections 3 and 5.
- `data/c428.txt.xz`: the input list; `data/c638.txt.xz`: the v1.0 list (a subset of it).
- `data/below640/hybrid_430.tar.xz` and `cross_430.tar.xz`: every chunk's output of the two band passes;
  `hybrid_430.tsv` and `cross_430.tsv`: per chunk, the counts, nodes, run time, input hash and sha256 of the output
  (`python3 code/check_below640.py --tsv` rewrites them from the archives).
- `data/below640/n500.tar.xz`: the outputs of the three n ≥ 500 runs.
- `data/pass_reference.tar.xz`, `data/pass_fast.tar.xz`, `data/chunks_*.tsv`, `data/excl2/`: v1.0 (n ≥ 640).
- `scripts/`: the scripts as they ran (Spanish comments; they assume a working layout with `bin/`, `out/` and
  `c428.txt` or `c638.txt` next to them, so they are a record, not ready-to-run tools). `run_cross_430.sh` ran the
  cross pass; `run_hybrid_430.sh` ran part of the hybrid pass (the other chunks used unpublished helper scripts
  with the same command and acceptance test). A chunk only counted when its summary reported read = checked = the
  chunk's lines (and 0 open for `cruce`). The others are from v1.0.

`SHA256SUMS` covers the files in this repository (`sha256sum -c SHA256SUMS`). `HASHES_EXTERNAL.txt` lists the inputs,
third-party sources and binaries that are not shipped under those names.

## Compute

The times are sums over single-threaded processes.

- 430 ≤ n ≤ 499: `excl_hibrido` 27.2 h of CPU time (500 chunks; most of them in rented cloud containers, the rest on
  our own Linux x86-64 machines, all with the same binary); `cruce` 118.7 h of CPU time (2,000 chunks on 4 Linux
  x86-64 machines, all with the same static binary).
- n ≥ 500: `excl_astra` 425 s in the first run (388 s in the archived rerun), `comprueba` 1,158 s (with up to length 10; the run archived here used 8), `corto`
  about 2 h; the list itself about 41 s.
- n ≥ 640 (v1.0): about 107 h of wall-clock time over the per-chunk runs (68.5 h reference, 38.4 h ours), plus
  Seijo's `excl2.cpp` at n1 = 640.

## AI use

- **Claude Opus 5.5** (Anthropic), in Claude Code: checked the literature and the novelty, wrote `excl_rapido.cpp`,
  the proofs in `PRUNING.md`, the census `censo_dfs.cpp`, the checking scripts and the run scripts, ran the passes,
  assembled this repository and drafted this text.
- **GPT-6.3 Astra** (OpenAI), in Codex: wrote `excl_astra.cpp` with the grouping idea and its proof (the basis of
  `METHOD_BELOW640.md`, sections 1–4), and `comprueba.cpp` (its first version, with witnesses 3–6, was written by a
  separate instance of the same model without reading `excl_astra.cpp`; the author of `excl_astra` then extended it
  to longer witnesses).
- **Gemini 4 Neon** (Google): proposed the extra pruning rules of v1.0, and wrote `excl_hibrido.cpp` from
  `excl_astra.cpp` (longer witnesses, 128-bit masks, subtree cut, band), with its tests.
- **Claude Opus 5.6** (Anthropic), with a clean context: validated `excl_astra`, `comprueba` and `excl_hibrido`
  (read the proofs and the code, fuzzed them, broke rules on purpose), and wrote and tested `corto.cpp` and
  `cruce.cpp` as independent checks. Another clean-context instance read the code of all five programs and refereed
  both versions of this text before publication. Their corrections are applied.

I chose the problem, set the rules and the compute limits, lent the machines, read the write-up and take
responsibility for it.
