# FA_004 — Relation pruning with labeled-group relations up to weight 6 (7) does not reach OBTM ≥ 36

Status: FAILED (method insufficient at every feasible weight). Evidence:
CLAUDE_EXP_004 (exact ball to weight 6, sampling at weight 7) and CLAUDE_EXP_006
(growth of the pruned language).

## Numbers

| R = minimal reducible words of weight ≤ W | \|R\| | growth rate of R-free language | reduction vs 20.730510 | R-free words of weight ≤ 35 / N |
|---|---:|---:|---:|---:|
| none (canonical words) | 0 | 20.730510 | 0 | 2.2571 (exact) |
| W = 4 | 229 | 20.713558 | 0.082% | 2.1978 |
| W = 5 | 9,534 | 20.688014 | 0.205% | 2.1143 |
| W = 6 | 167,477 | 20.667322 | 0.305% | **2.0509** |
| W = 7 (estimate) | ≈ 1.8·10⁶ | ≈ 20.657 | ≈ 0.35% | ≈ 2.02 |

Notes on the table:

* The counts in the column "words / N" for W = 4, 5, 6 are exact integers
  (CLAUDE_EXP_006), rounded here to 4 decimals. The growth rates are long double.
* The W = 7 row is extrapolated, not computed. Sampling 2·10⁶ weight-7 words gives
  1.63·10⁶ ± 0.04·10⁶ minimal reducible words of weight 7, a density of
  r₇/λ⁷ = 0.099%. In the computed rows, adding patterns of density ρ lowered the
  growth rate by about ρ/2 (ratios 0.524, 0.507, 0.503 for W = 4, 5, 6). The row
  assumes 0.5 again.

A proof needs a ratio below 1, i.e. a growth rate ≤ 20.254 (a 2.30% reduction).
Corner conditioning adds < 0.4% for OBTM (FA_001). The best feasible
combination is therefore still about **2.0× too large**.

## Why it fails

The relation density `r_w/λ^w` of each new weight w (the growth rate falls by about
half of it) is:

| w | 3 | 4 | 5 | 6 | 7 (sampled) |
|---|---:|---:|---:|---:|---:|
| r_w/λ^w | 0.034% | 0.122% | 0.243% | 0.199% | 0.099% |

The densities peak at weight 5 and then *decrease*. The labeled-group shell
ratio confirms that the deficit is levelling off. Relative to 20.7305 it is:

| w | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|
| deficit | −0.11% | −0.26% | −0.35% | −0.37% ± 0.005% |

About 2.0 percentage points are still missing after W = 6, while weight 7 adds
about 0.05. Nothing in the measured trend suggests larger later contributions, but
weights ≥ 8 were not measured.

## What is learned

* Through weight 4, OBTM's visible coincidences are all genuine labeled-group
  relations: g₄ = vis₄ = 243,152. Through weight 6, only 0.05% of the group
  shell collapses further on the visible level (vis₆/g₆ = 0.99953).
* The labeled-group ball of OBTM radius 35 itself probably exceeds N (an
  extrapolation, not a proof). This is CLAUDE_CONJ_003: no group-relation pruning of any weight proves
  OBTM ≥ 36 by global counting.

Do not extend this method to larger W for OBTM 36.
