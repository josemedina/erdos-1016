# Correctness of the extra pruning rules in `code/excl_rapido.cpp`

The rules A–E below were suggested during a review by Gemini 4 Neon. They are proved here and were implemented
separately. Everything else (the reduction to chord diagrams, the forms, rule 0 and the two Hall prefix tests) is
D. Seijo's method: `PROOF.md` and `code/excl.cpp` of github.com/palmentropyc/erdos-1016 at commit 2f1ef0c.

## Setting

A diagram with k chords has arcs a_0, …, a_{2k−1} ≥ 0 (integers), and n = Σ a_i. Each *form* f (a cycle of the
diagram) uses t_f chords and the set S_f of arcs:
- its length is ℓ_f = t_f + a(S_f);
- its deficit is d_f = n − ℓ_f = a(S̄_f) − t_f.

If C_n plus the k chords is pancyclic, then every L ∈ [3, n] is the length of some valid form. A form is invalid when
an arc in its set fb_f has length 0. **Different forms may give the same length, but one form gives only one.**

The search (mode "all n ≥ n1") keeps a state lb_i ≤ a_i ≤ ub_i and fixes arcs (lb = ub). A pruning rule is
*correct* if every assignment that is compatible with the state, has n ≥ n1 and is pancyclic is still compatible
with the pruned state. With correct rules, "no solution" is still a proof.

Notation for a state:
- s = Σ lb_i, F = the free arcs, se = max(s, n1). **Every solution has n ≥ se**, since n = Σ a ≥ s and only n ≥ n1
  is searched.
- For a form f: l0_f = t_f + lb(S_f) ≤ ℓ_f is a lower bound on its length, and l1_f = lb(S̄_f) − t_f ≤ d_f is a lower
  bound on its deficit.
- The length is *fixed* if S_f ∩ F = ∅ (then ℓ_f = l0_f). The deficit is *fixed* if S̄_f ∩ F = ∅ (then d_f = l1_f).

## A. Cross bounds

If the length is fixed: d_f = n − ℓ_f ≥ se − l0_f, and also d_f ≥ l1_f. So dm_f = max(l1_f, se − l0_f) is a lower
bound on the deficit. In the same way, if the deficit is fixed: ℓ_f = n − d_f ≥ se − l1_f, so lm_f = max(l0_f, se − l1_f)
is a lower bound on the length. Both are valid lower bounds. They only raise lower bounds, so the Hall tests keep
counting every form that can still reach a value. ∎

## B. Useless and duplicate forms

- A fixed length l0 < 3 is not in [3, n]. Its deficit is n − l0 > n − 3, so it gives none of the lengths n − j with
  j ≤ n − 3 either. The form is dropped.
- A fixed deficit l1 < 0 would mean a length n − l1 > n. The form is dropped.
- Two forms with the same fixed length ℓ also have the same deficit n − ℓ, for every n. They give exactly the same
  values. In any assignment of the needed values to distinct forms, at most one of the two is used: using both would
  give the same value twice. So counting one of them keeps every Hall bound valid. The same holds for two forms with
  the same fixed deficit. ∎

**B′.** Let *alive* be the number of valid forms left after B. The lengths 3..n are n − 2 distinct values, and each
needs a distinct alive form (the dropped forms add no new value). So n − 2 ≤ alive. Since n ≥ se, alive < se − 2
means there is no solution. ∎

## C. Joint (short lengths, short deficits) count

Fix L ∈ [3, n1 − 1].
- The lengths 3..L are L − 2 values, and each needs a form with ℓ ≤ L.
- The deficits 0..n1−L−1 are n1 − L values. They are the lengths n − j ≥ n − n1 + L + 1 ≥ L + 1 (because n ≥ n1), all
  of them ≥ 3 and ≤ n. Each needs a form with d ≤ n1 − L − 1.

The two groups of lengths are disjoint, so (L − 2) + (n1 − L) = n1 − 2 distinct forms are needed. A form with
lm_f > L and dm_f ≥ n1 − L can serve neither group. Hence alive − #{f : lm_f > L, dm_f ≥ n1 − L} ≥ n1 − 2 for every
L, or there is no solution. ∎

## D. Propagation at a tight Hall prefix

In the length-side Hall test, let x be the first value where the spare count reaches 0 just after an uncovered
value. Let M be the number of values in [3, x] not covered by fixed lengths, and O the counted forms (alive, length
not fixed) with lm ≤ x. Spare 0 means |O| = M. Each uncovered value needs a distinct form of length ≤ x, and only
forms in O can provide one. So in every solution all forms in O have ℓ ≤ x.

For f ∈ O and a free arc i ∈ S_f: a_i ≤ ℓ_f − t_f − lb(S_f ∖ {i}) ≤ x − (l0_f − lb_i), that is,
**a_i ≤ lb_i + x − l0_f**.

Duplicates dropped by B. Note that l0_f + l1_f = lb(S_f) + lb(S̄_f) = s for every form. So two forms with the
same fixed deficit l1 also have the same l0, and hence the same lm = max(l0, se − l1). If one of them has lm ≤ x, so
does its representative, which is then in O. Both always have the same length, so the dropped form also has ℓ ≤ x
in every solution, and the bound applies to it as well. (Duplicates with a fixed length are not in O.) Forms with a
fixed deficit and l1 < 0 have lm ≥ se − l1 > se ≥ x, so they are not included.

The deficit side is the same with d_f = a(S̄_f) − t_f. If x′ is the first tight prefix of deficits, then for f with
dm_f ≤ x′ and a free arc i ∈ S̄_f: **a_i ≤ lb_i + x′ − l1_f**. The duplicate argument is symmetric: equal fixed
lengths give equal l1, hence equal dm. Forms with a fixed length l0 < 3 have dm ≥ se − l0 > se − 3 ≥ n1 − 3 ≥ x′,
so they are not included either. ∎

## E. Global slack

By B′, n ≤ alive + 2, and n = s + Σ (a_j − lb_j) ≥ s + (a_i − lb_i). So **a_i ≤ lb_i + alive + 2 − s**. ∎

## Search

The program branches on a free arc b in two ways: a_b = lb_b (fix it) or a_b ≥ lb_b + 1. Every value is covered by
one of the two branches. A state with lb_i > ub_i has no solution. When every arc is fixed, n = s, and the lengths
3..n are checked exactly as in `excl.cpp`. The initial bound ub_i = C + 2 is valid because n ≤ C + 2.

## Tests that the rules do not over-prune

See the README: complete solution lists that match `excl.cpp` exactly, and the two full passes at n1 = 640, which
agree chunk by chunk.
