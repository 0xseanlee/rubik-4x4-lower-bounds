# FA_005 — Relation pruning with labeled-group relations up to weight 5 (6) does not reach BTM ≥ 31

Status: FAILED (method insufficient at every feasible weight). Evidence:
CLAUDE_EXP_004 (exact ball to weight 5, sampling at weight 6) and CLAUDE_EXP_006.

## Numbers

| R = minimal reducible words of weight ≤ W | \|R\| | growth rate of R-free language | reduction vs 38.251039 | R-free words ≤ 30 / N (global) |
|---|---:|---:|---:|---:|
| none | 0 | 38.251039 | 0 | 59.255 (exact) |
| W = 4 | 13,680 | 37.978083 | 0.714% | 48.535 |
| W = 5 | 500,540 | 37.861872 | 1.017% | **44.769** |
| W = 6 (estimate) | ≈ 1.03·10⁷ | ≈ 37.80 | ≈ 1.2% | ≈ 43 |

* The W = 6 row is extrapolated, not computed. Sampling 2·10⁶ weight-6 words gives
  9.78·10⁶ ± 0.15·10⁶ minimal reducible words of weight 6, a density of
  r₆/λ⁶ = 0.31%. In the computed rows, a density ρ lowered the growth rate by about
  ρ/2 (0.573 for W = 4, 0.515 for W = 5); the row assumes 0.51.
* The W = 4 and W = 5 counts are exact integers (CLAUDE_EXP_006), rounded here.
* The proof needs a *fiber* with fewer than F words at budget 30. Corner
  conditioning alone leaves 17.844× (exact, CLAUDE_EXP_007), so the R-free
  language would need growth ≤ 34.748 (a 9.16% reduction) in the best fiber.
* The product automaton (Aho–Corasick states × 3,674,160 corner states) is too
  large to evaluate. Suppose instead that pruning reduced the best fiber by the
  global factor: it would still hold ≈ 13.5·F (W = 5) or ≈ 13·F (W = 6) words.
  **This assumption was not tested**: no per-fiber pruned count was computed, so
  these two figures are heuristic.
* Even with relations to weight 5, the global count at BTM budget 29 is still
  1.18·N > N. So pruning alone does not even reproduce BTM ≥ 30; that bound needs
  the corner fibers.

## Why it fails

Relation densities per weight, r_w/λ^w (the growth rate falls by about half of these):

| w | 2 | 3 | 4 | 5 | 6 (sampled) |
|---|---:|---:|---:|---:|---:|
| r_w/λ^w | 0.205% | 0.413% | 0.628% | 0.595% | 0.312% |

They peak at weight 4. The labeled-group shell deficit is levelling off:

| w | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|
| deficit | −0.44% | −0.79% | −1.14% | −1.24% ± 0.01% |

The required average reduction is 9.16%; weights ≤ 5 give 1.02% and weight 6 about
0.16% more.

## What is learned

* BTM has many more short relations than OBTM. Its weight-2 relations are exactly
  the three commutations of CLAUDE_CONJ_001, now certified.
* BTM also has a much larger visible-only (centre-coset) collapse:
  vis_w/g_w = 0.99768, 0.99389, 0.98968 at w = 3, 4, 5.
* That collapse depends on centre colours. It may be used only at the prefix of a
  word (CLAUDE_PROOF_001 remark 1), so it yields at most a constant factor, not a
  growth-rate reduction.

Do not extend this method for BTM 31.

## Addendum (session 3, CLAUDE_EXP_011 and EXP_009)

* The uniform-pruning assumption behind the ≈ 13·F figure was tested on two corner
  quotients (corner orientation with 729 states; corner permutation with 5040).
  Relations of weight ≤ 4 were used, at D = 30.
* In the fiber with the fewest words, pruning keeps 1.014× (ORI) and 1.015× (PERM)
  the global pruned/unpruned ratio. Hard fibers are pruned *less*, so the uniform
  figure is optimistic.
* Shell sampling to weight 7 (relation densities 0.595, 0.305, 0.149% at w = 5–7)
  extrapolates to |B_G(30)| ≈ 41.5·N, ≈ 12.5·F in the best fiber under uniformity.
  This is what *all* group relations together could give, still a factor of about
  12.5 too many.
* The verdict stands.
