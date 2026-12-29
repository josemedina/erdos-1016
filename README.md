# Erdős problem #1016: h(n) = 10 for 640 ≤ n ≤ 667

h(n) is the least number of chords that make the cycle C_n pancyclic, that is, that give a cycle of every length
3, …, n. Equivalently, m(n) = n + h(n) is the fewest edges of a pancyclic graph on n vertices (OEIS A105206).

## Result

**No graph C_n + 9 chords is pancyclic for any n ≥ 640** (computer proof, two search programs). Fewer chords cannot
work either, since adding a chord keeps a graph pancyclic.

The chords {0,6} {1,4} {4,199} {5,7} {7,32} {32,81} {33,88} {88,101} {101,198} {198,391} make C_n pancyclic for
393 ≤ n ≤ 779 (D. Seijo, below). Together these give

> **h(n) = 10, i.e. m(n) = n + 10, for every 640 ≤ n ≤ 667.**

For n ≥ 668 this was already known; our search covers that range again with one more program. h(n) is still 9 or
10 for 398 ≤ n ≤ 639.

## What was known

- N. Hongthawee, github.com/opalInwza007x/erdos1016-pancyclic: h(n) = 9 for 207 ≤ n ≤ 397, and 8 chords never
  suffice for n ≥ 207.
- D. Seijo, github.com/palmentropyc/erdos-1016 (commit 2f1ef0c):
  - the 10-chord construction above;
  - no 9-chord graph for n ≥ 668, checked with two programs of his (`excl.cpp` and `excl2.cpp`);
  - so h(n) = 10 for 668 ≤ n ≤ 779, and h(n) = 11 for 1302 ≤ n ≤ 1412.

  Verdict VERIFIED on erdosproblemaday.com (27 Dec 2026). The reviewers there reran his programs and did not write a
  search of their own.
- KNT, github.com/JWKNT/erdos1016: ⌈log₂(n/96)⌉ + log* n ≤ h(n) ≤ ⌈log₂(n/8)⌉ + log* n for all n.

## Method

Seijo's reduction (his `PROOF.md`):
- A graph C_n + k chords becomes a chord diagram with free arc lengths.
- Each cycle is a linear form in the arcs.
- A branch-and-bound over the arcs, with counting tests on short lengths and short deficits, covers every n ≥ n1 in
  one search.

There are 966,156 nine-chord diagrams up to rotation and reflection. Only the **102,586** with at least 638 cycles can
carry a pancyclic graph with n ≥ 640, and all of them were searched twice. Both passes split them the same way: 500
chunks, where chunk i holds the lines NR ≡ i (mod 500) of `data/c638.txt`.

1. **Reference pass:** Seijo's `excl.cpp`, unchanged, at commit 2f1ef0c. It is not redistributed here; its sha256 and
   the binary's are in `HASHES_EXTERNAL.txt`. Before the run it reproduced exactly the published node counts of two
   of his chunks at n1 = 668. Result: **0 solutions**, 38,159,518,814 nodes.
2. **Our pass:** `code/excl_rapido.cpp` is a separate program derived from the same method. It uses the same
   reduction, final check, Hall tests and branching choice as `excl.cpp`, plus five extra pruning rules (A–E), each
   proved in `PRUNING.md`. Its Spanish comments call that file `podas.md`. Result: **0 solutions**, 8,486,250,546
   nodes.

The two passes agree chunk by chunk. Every chunk has the expected number of diagrams in both, no chunk has a
solution, and none failed. To check this from the archived outputs: `python3 code/check_chunks.py`.

## Checks

- **Input list, by an independent program.** `code/censo_dfs.cpp` (with `code/canon.py`) has its own enumeration and
  canonical form, and counts cycles by depth-first search on the cubic multigraph instead of by chord subsets. It
  gives the same 102,586 diagrams with the same cycle counts. It also gives the same class counts and maxima for
  k = 2…7: 2, 5, 17, 79, 554, 5283 classes.
- **The extra rules do not over-prune (tested).** With every solution listed (ALL=1), `excl_rapido` and `excl.cpp`
  give identical solution lists for (k, n1) = (4, 20), (4, 24), (5, 30) [606,821 solutions], (5, 37) and (5, 40).
- **Seijo's exclusion, rerun.** At k = 9, n1 = 668, `excl_rapido` finds no solution in the same 58,826 diagrams
  (21.2 M nodes against 90.8 M).
- **Same rules, two implementations.** On 150 random diagrams at n1 = 640, `excl_rapido` visits exactly the same
  number of nodes (7,830,456) as an implementation of the same rules by Gemini 4 Neon, which proposed them. This
  shows the two implementations agree; it does not show the rules are sound. Soundness is the job of `PRUNING.md` and
  the tests above.
- **Referee's soundness fuzz.** Before publication, a referee (Claude Opus 5.6, clean context) ran the pruning test
  on about 1.15 million search states that contain a known pancyclic solution, for k = 4, 5, 9 and 10. This included
  the 10-chord graph at n1 = 640, and following each solution down the program's own search tree. No solution was
  ever pruned, and two deliberately broken rules were caught. The referee also rebuilt and reran one chunk (262) with
  identical output.
- **Seijo's `excl2.cpp` at n1 = 640 (added 29 Dec 2026, after submission).** Run unchanged over all 400 parts. It
  enumerates the matchings itself, does not use `c638.txt`, and finds **no solution**. It searched 102,586 diagrams,
  the same number as our list, in 26.6 G nodes. At n1 = 668 it reproduces Seijo's published figures exactly. Outputs
  and builds: `data/excl2/`.
- **Not done.** A full k = 9 positive control (recovering Hongthawee's 9-chord graph through the complete search):
  it did not finish within a 25-minute timeout at n1 = 397, nor within 2 minutes per diagram at n1 = 300.

## Limits

- Both passes rest on the same reduction (Seijo's), so an error in it would affect both.
- `excl_rapido` follows `excl.cpp` closely. Seijo's second program, `excl2.cpp`, is more independent. It was not run
  at n1 = 640 for the submission; it has been since (see "Checks").
- The extra rules are proved by hand, not formally.
- Going below 640 is expensive: on a sample, n1 = 630 costs at least seven times as much as 640.

## Reproduce

```sh
c++ -O3 -march=native -std=c++17 -o excl_rapido code/excl_rapido.cpp
xz -dk data/c638.txt.xz            # 102,586 diagrams: 18 mate indices and the number of cycles
awk 'NR%500==0' data/c638.txt | ./excl_rapido 9 640    # chunk 0; repeat for 0..499
python3 code/check_chunks.py       # checks the archived outputs of both passes
```

`scripts/` holds the scripts as they ran. They use a different working layout (`bin/`, `out/`, `c638.txt` next to
the script) and have comments in Spanish, so they are kept as a record, not as ready-to-run tools:
- `run_reference.sh` and `run_fast.sh` run the two passes (the comment in `run_fast.sh` says 5 processes; it ran
  with 2);
- `helper.sh` lets other machines take chunks from the top;
- `status.sh` shows progress.

`data/` contains:
- `pass_reference.tar.xz` and `pass_fast.tar.xz`: every chunk's output;
- `chunks_reference.tsv` and `chunks_fast.tsv`: per chunk, the diagrams, solutions, nodes, run time in seconds and
  sha256 of the output.

`SHA256SUMS` covers the files in this repository (`sha256sum -c SHA256SUMS`). `HASHES_EXTERNAL.txt` lists the
input, third-party sources and binaries that are not shipped under those names.

## Compute

The per-chunk run times add up to about 107 hours: 68.5 h for the reference pass and 38.4 h for ours. These are
wall-clock times of single-threaded processes, not measured CPU time. The runs used 4 Linux x86-64 machines, all with
binaries of the same sha256, and a test chunk gave identical output on each.

## AI use

Claude Opus 5.5 (Anthropic), in Claude Code, did the following:
- checked the literature;
- wrote `excl_rapido.cpp`, the proofs in `PRUNING.md`, the independent census and the checking scripts;
- ran everything and drafted this text.

The pruning ideas came from a review by Gemini 4 Neon (Google). Claude proved each rule before using it. A Claude
Opus 5.6 instance with a clean context refereed the text, the proofs, the code and the data before publication. It
found no mathematical error, and its corrections to the text are applied.

I chose the problem, set the rules and the compute limits, read the write-up and take responsibility for it.
