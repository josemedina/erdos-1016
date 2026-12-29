# Seijo's `excl2.cpp` at n1 = 640 (added 29 Dec 2026, after submission)

`excl2.cpp` is D. Seijo's second exclusion program (github.com/palmentropyc/erdos-1016, commit 2f1ef0c,
`code/excl2.cpp`, sha256 `4136f8ad908d4e695c79783421c650152d7856d95d1272992394ae5bc7901a09`). It is not
redistributed here. It enumerates the 9-chord matchings itself, so it does not use our input list `c638.txt`.
It was run unchanged as `excl2 9 <n1> <part> 400` for every part 0…399.

| n1 | matchings | diagrams searched | solutions | nodes |
|---:|---:|---:|---:|---:|
| 668 | 34,459,425 | 58,826 | 0 | 70,692,252 |
| 640 | 34,459,425 | 102,586 | 0 | 26,575,714,336 |

- `excl2_k9_n668.txt`: the 400 output lines at n1 = 668. The totals match the figures Seijo published.
- `excl2_k9_n640.txt`: the 400 output lines at n1 = 640, in part order. **No part has a solution.** The 102,586
  diagrams it searched are as many as the diagrams with at least 638 cycles in `data/c638.txt.xz`. That list was
  built by a different program.

Totals: `awk '{for(i=1;i<NF;i++) if($i~/^(matchings|searched|solutions|nodes)$/) t[$i]+=$(i+1)} END{for(k in t) print k, t[k]}' excl2_k9_n640.txt`

## Builds

The parts ran on several machines. Each binary was built from the same source file (sha256 above):

- `g++ -std=c++17 -O3` (g++ 14.2, x86-64, Linux): n1 = 668 and parts 0–192 at n1 = 640;
- `g++ -O3 -march=x86-64-v2 -static` (g++ 14.2): binary sha256
  `5cbc8c4b7b9b36d9fa18f3c2d6bfffabb91122403a9e6c6adb18964d293c6d79`, used on the other Linux x86-64 machines;
- `clang++ -std=c++17 -O3` on one Apple M1 machine.

Before taking parts, every machine's binary reproduced an n1 = 668 output line exactly. The portable binary also
reproduced part 170 at n1 = 640, and three of the Apple machine's parts at n1 = 640 were recomputed on Linux with
identical output.
