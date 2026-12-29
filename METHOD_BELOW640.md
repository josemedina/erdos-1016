# The searches below 640: why "0 solutions" is an exclusion

This file covers the programs added in v2.0: `code/excl_astra.cpp`, `code/comprueba.cpp`, `code/excl_hibrido.cpp`,
`code/corto.cpp` and `code/cruce.cpp`. All of them use D. Seijo's reduction to chord diagrams (`PROOF.md` and
`code/excl.cpp` of github.com/palmentropyc/erdos-1016 at commit 2f1ef0c) and the notation of `PRUNING.md`, section
"Setting". The source files have comments in Spanish.

Like `excl.cpp`, the programs work in Seijo's model: an assignment of arc lengths that covers every length 3..n with
valid forms. A graph that is pancyclic gives such an assignment, so "no assignment" excludes the graph. An assignment
that is found still has to be checked on the real graph (the model may contain spurious ones); the solutions that
`excl_hibrido` found in the positive controls at n = 397 were checked by depth-first search on the graph.

None of these programs has a node or time limit: a run either finishes the search or fails, so "0 open" in a summary
only records that it finished.

## 1. Zero arcs and valid forms

Write Z = {i : a_i = 0}. A form f is a cycle of the diagram; B_f is the set of arcs it skips although it visits both of
their end points. When two points of the diagram fall on the same vertex of C_n (a zero arc between them), a simple
cycle of the graph lifts to a cycle of the diagram that cannot skip a zero arc between two visited points. So the forms
with B_f ∩ Z ≠ ∅ are invalid and are dropped, as in `excl.cpp`. Some forms that are kept may still not be cycles of
the graph (when three or more chord ends share a vertex); keeping them only enlarges the search. Every L ∈ [3, n] needs a valid form of length L, and one form
gives one length, so at least n − 2 valid forms are needed.

## 2. The grouping lemma

Fix Z and fix some of the positive arcs; let F be the arcs still free. Give each valid form the pair

  (R_f, c_f) = (S_f ∩ F, t_f + Σ_{i ∈ S_f \ F} a_i).

Its length will be c_f + Σ_{i ∈ R_f} a_i. **Two forms with the same pair have the same length in every completion.** If
there are q distinct pairs, every completion gives at most q distinct lengths, so q ≥ n − 2 ≥ n1 − 2 is necessary. ∎

Two consequences are used everywhere:
- Fixing more arcs can merge pairs, never split them. So a branch that already fails the bound fails in every
  refinement.
- Adding more zeros removes forms (they become invalid) and fixes more arcs (at 0). Neither separates two equal pairs.
  So if the bound fails for a zero set Z with the other arcs merely free, it fails for every Z' ⊇ Z: the whole subtree
  of zero sets can be cut. When a zero is added, the programs go back to the list of individual forms with their own
  B_f, so removing one representative never removes its whole group by mistake.

Example: forms with lengths 1 + a_i + a_j + a_u and 2 + a_u + a_v merge once a_i = a_j = a_v = 1: both are 3 + a_u, while
u is still free. Rule B of `PRUNING.md` is the special case of a fixed length or a fixed deficit.

## 3. `excl_astra.cpp` (all n ≥ n1)

1. **Zero sets.** Enumerate Z by adding indices in increasing order, so each set appears once. Keep the union of the
   forms invalidated by the zeros; if more than C − (n1 − 2) forms are lost (C = number of forms), no extension of Z can
   work either. A failure of the search for the exact set Z with all other arcs positive only rules out that exact Z.
2. **Short witnesses.** With every arc outside Z positive, a form has minimum length b_f = t_f + |S_f \ Z|. For
   n1 ≥ 6 the program asks for witnesses of lengths 3, 4, 5, 6 at the same time. At step x, with X the positive arcs
   already fixed (excess e_i = a_i − 1), a form with b_f ≤ x can give x only if the remainder
   r = x − b_f − Σ_{i ∈ S_f ∩ X} e_i is ≥ 0. Then every way of spreading r over its unfixed arcs is tried (all
   multisets of size r on S_f \ (Z ∪ X)). A form whose length is already fixed at x passes without new constraints.
   After the witnesses of 4 and 6, the bound of section 2 is applied. Every solution picks some form for each length
   and so follows one of these branches; the bound never cuts that branch. If no branch survives, Z is excluded.
3. **General solver.** If a branch survives, the program restarts a complete search for the same Z without the
   witness constraints: forms as (R, l) pairs, the bound q ≥ max(s, n1) − 2, Hall-type prefix counts on short lengths
   and short deficits (as in `excl.cpp`), forced propagation when only one form can reach the first missing value, and
   a two-way split (arc = its lower bound, or arc ≥ lower bound + 1). With one free arc, every n from max(s, n1) up to
   q + 2 is tried and each length is checked directly. The search terminates: each step lowers the number of free
   arcs or raises s, and s ≤ C + 2.
4. **Bit widths.** The witness filter stores, per R, a 32-bit set of constants c ≤ 18 + k ≤ 28; excesses fit in 3
   bits since a_i ≤ 6 there. The solver's hash keys use 20 bits of mask and 12 of length, compared in full.

## 4. `comprueba.cpp` (all n ≥ n1, criterion only)

The first version (witnesses 3–6) was written by a separate instance of the same model without reading
`excl_astra.cpp`; the author of `excl_astra` then extended it to longer witnesses. It finds the cycles by depth-first search on edges, computes B_f from the
visited vertices, enumerates the zero sets (with the subtree cut of section 2), and for each one requires witnesses
of every length 3..u, enumerating positive compositions directly and merging equal functions after each arc is
fixed. It only answers "excluded" (every branch fails a witness or the bound of section 2) or "inconclusive". With
u = 8 it excludes all 404,446 diagrams with ≥ 498 cycles. Constants are at most 9 + Σ_{j=3..10} j = 61, so its
64-bit tables are exact. It handles at most 9 chords.

So for n ≥ 500 the statement checked by `comprueba` is a finite disjunction: in each diagram, for each zero set and
each compatible choice of witnesses of lengths 3..8, either a witness is missing or fewer than 498 distinct functions
of the free arcs remain.

## 5. `excl_hibrido.cpp` (band n1 ≤ n ≤ n2)

`excl_astra.cpp` with these changes:
- **Witnesses up to wmax = 14** (lengths 3..14) instead of 6, with the bound of section 2 checked after the witnesses
  of 4 and of every length ≥ 6. Masks are 128-bit and excesses use four bit planes (0..15).
  Overflow: the fixed arcs sum to at most Σ_{x=3..14} (x − 1) = 90, so with k ≤ 10 a constant is at most 112 < 128
  (the source comment says 100, assuming every witness uses a chord; the bound without that assumption is 112); an
  excess is at most 13 ≤ 15. Both limits are also checked at run time (`abort()`).
- **Subtree cut** on zero sets (section 2), and the forms are deduplicated by (positive arcs, number of chords) after
  the forms forbidden by the exact Z are dropped. When Z grows, the program restarts from the original list.
- **Upper band n ≤ n2.** A solution has n ≤ n2, so: a form whose length is fixed at L > n2 or L < 3 gives no value in
  [3, n] and is not counted; a branch with Σ lower bounds > n2 is dead; the last free arc only tries n ≤ n2. None of
  these removes an assignment with n1 ≤ n ≤ n2. "0 solutions" with n2 = 499 excludes exactly 430 ≤ n ≤ 499; n ≥ 500
  is covered separately.
- Strict input checks (malformed, truncated or repeated lines; wrong cycle count) and the sha256 of the raw input in
  the summary; write errors give a non-zero exit code.

## 6. `corto.cpp` and `cruce.cpp` (written for the validation)

Neither shares code with `excl_astra`, `comprueba`, `excl_hibrido` or the v1.0 programs. They share the reduction and
the lemma of section 2. Cycles are found by depth-first search on the cubic multigraph.

**Phase 1 (both).** They do not enumerate zero sets. For L = 3, 4, …, U in order: if a form already has length L the
step passes; otherwise, for each form that can still reach L, fix its unfixed arcs to every combination of values ≥ 0
with total length exactly L, and mark the arcs of its B_f as ≥ 1 (the witness must be valid). Every solution has some
valid form of length L for each L ≤ U ≤ n, and its own arc values are one of the combinations tried, so it survives
in some branch. When an arc is fixed at 0, the forms with that arc in B_f are dropped. Both programs skip a witness when another
form with the same pair has a weaker validity condition (its B_f, minus the arcs known to be ≥ 1, is a subset of
this one's). Prune when the number of distinct pairs (section 2) among the remaining forms is below n1 − 2 (`cruce`
does not count fixed lengths outside [3, n2]).

- `corto k n1 U`: answers "excluded" when no branch reaches U, "inconclusive" otherwise.
- `cruce k n1 n2 U`, **phase 2:** every branch that reaches U is closed from that same state by a complete two-way
  search (a_i = its bound, or a_i ≥ bound + 1). The only prunings are (P1) the bound of section 2 with max(s, n1),
  (P2) the prefix counts on lengths and deficits, and (P3) s ≤ n2. "0 solutions and 0 open" is an exclusion of
  n1 ≤ n ≤ n2. Its summary also prints an FNV-1a 64 hash of the input.

## 7. Tests (summary; details in the README)

- Full solution lists identical to Seijo's `excl.cpp` or to the validation's plain search on small cases
  (k = 2…7, with and without a band).
- Positive controls from the root: the 15 diagrams that carry Hongthawee's 9-chord graphs at n = 397 (`excl_astra`,
  `excl_hibrido` and `cruce` find a solution in all 15; those of `excl_hibrido` were checked pancyclic by DFS on the
  graph; `comprueba` and `corto` correctly answer "inconclusive" on all 15) and Seijo's 10-chord graph at n1 = 779.
- Fuzzing against known and planted solutions (k = 6…10, including k = 9 with n between 430 and 520 and almost no
  slack): no solution was ever lost, no n outside the band was reported. Deliberately broken rules were caught.
