# CLAUDE_PROOF_002 — Wing-sign refinement of corner fibers (half-turn metrics)

Status: **THEOREM (elementary; draft 2026-12-24; not independently reviewed;
not machine-checked). Its numerical usefulness for OBTM/BTM is OPEN (expected
small; see §4).** No novelty claimed: the SSQTM ≥ 38 package of this
repository already uses the corner-sign × wing-sign product for the
quarter-turn metric. The point here is the *half-turn* metrics, where the sign
is not tied to length but still splits each fiber.

## Statement

For an anchored corner configuration `u` and `s ∈ Z/2`, let
`X(u,s)` be the set of visible positions with corners `u` and wing-permutation
sign `s` (relative to solved, in the anchored frame).

1. `|X(u,0)| = |X(u,1)| = F/2`, where `F = 24!·24!/(4!)^6`.
2. For a syllable `(i, (0,c,b,a))` (PROOFS.md §2 normalization), the wing sign is
   `b + c (mod 2)` and the corner action is `T_i^a`.
3. Hence if `B_D(u,s)` counts alternating words of weight ≤ D whose corner image
   is `u` and whose wing sign (sum over syllables) is `s`, and
   `B_D(u,s) < F/2` for some `(u,s)`, then some position has `d_M(s_0,x) > D`.

## Proof

*Sign is well defined on visible positions.* The two wings of each color pair
are distinguished by the sign of `det(n_1, n_2, p)` for ordered colors with
normals `n_1, n_2` and position vector `p` from the cube center (PROOFS.md §1;
preserved by every layer turn and proper rotation). Thus a visible anchored
position determines a permutation of the 24 wing slots, and its sign.

*Population.* By the legality theorem (Bonzio–Loi–Peruzzi Thm 3.1, REPORTED
BASELINE; also the repository's sticker order certificate), for fixed corners
`u` the labeled completions are: all `24!` wing permutations (orientations
forced) and all labeled center permutations of sign equal to `sign(u)`. Every
visible center pattern has `(4!)^6/2` labelings of each sign, so every
(wing permutation, visible center pattern) pair occurs, independently. Exactly
half the wing permutations are even. Hence `|X(u,s)| = (24!/2)·24!/(4!)^6 = F/2`.

*Signs of moves.* A quarter turn of an outer layer moves 8 wings in two
4-cycles (even). A quarter turn of an inner layer moves 4 wings in one 4-cycle
(odd). Half turns are squares (even). A proper quarter rotation is the product
of the four layer quarter turns on its axis: even·odd·odd·even = even; so all
24 proper rotations are even. A physical move with layer exponents
`(e_0,e_1,e_2,e_3)` has wing sign `e_1 + e_2 (mod 2)`; re-anchoring applies a
rotation (even) and gives `c = e_1−e_0`, `b = e_2−e_0`, with
`b + c ≡ e_1 + e_2 (mod 2)`. The corner statement is PROOFS.md §2.

*Conclusion.* Words with wing-sign total `s` and corner image `u` cover all
positions of `X(u,s)` within distance `D` (coverage fact + the sign of the
endpoint equals the sum of syllable signs). If fewer than `|X(u,s)|` such words
exist, some element of `X(u,s)` is not covered. ∎

## 4. Expected numerical effect (to be measured: OPEN_PROBLEMS OP-3)

`B_D(u,0) + B_D(u,1) = B_D(u)`. The refinement helps only if the split is
unbalanced:

* **OBTM, D = 35:** every fiber has `B_35(u) ≥ 2.2482·F` (CLAUDE_EXP_001), so a
  win needs a fiber whose minority sign share is `< 1/(2·2.2482) = 22.24%`.
* **BTM, D = 30:** `min_u B_30(u) = 17.844·F`; a win needs minority share
  `< 2.80%`.

Both look unlikely after ~30 mixing steps, but the computation is cheap
(`2·3,674,160` states; ≈ 1.2 GB in double precision) and the transient
behavior of the sign is not obviously mixed for OBTM, where per axis only the
`Rw`-type residues (`b + c` odd) change the sign.

## Failure conditions

* If the legality theorem were wrong for some combination, `|X(u,s)|` could
  differ from `F/2`. The repository's order certificate (`solver/check.py`)
  matches the theorem's group order, which forces all combinations.
* An implementation must take the sign from the *normalized* residue
  `(0,c,b,a)`, i.e. `b + c`, not from the raw outer exponent `a`.
