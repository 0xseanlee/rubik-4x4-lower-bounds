# CLAUDE_EXP_012 — Exact coset-collision testbed (toy Schreier graphs)

Round 4, session 4 (2026-12-25), for directions A/B (CLAUDE_PROOF_003 §6).

Status:

* the toy numbers are **COMPUTATIONALLY CERTIFIED**: exact BFS on the toy graph, with
  every multiplicity counted;
* their relevance to the 4×4×4 positions is **EXPERIMENTAL EVIDENCE** only.

## Question

The random-coset model (CLAUDE_CONJ_005) treats the lifts of a position as independent
random elements. It predicts a Poisson multiplicity distribution and an uncovered
fraction of `e^{−μ}`. Moment certificates (CLAUDE_PROOF_003) depend on the true
multiplicity distribution.

The real distribution cannot be computed at radius 35. So this experiment builds a toy
pair of Schreier graphs of the same group, with the same costs, in which every
multiplicity can be counted.

## Toy

The two levels:

* **Labeled level X.** The permutation of the 7 non-anchor corner cubies (5040 states)
  times the ordered slots of the 4 centre stickers of one colour (`24·23·22·21`). That is
  1,285,320,960 states, all reachable.
* **Coloured level Y.** The same with the 4 stickers unordered:
  `5040 · C(24,4) = 53,555,040` states.

The projection `X → Y` is 24-to-1, exactly as `G → positions` is `|H|`-to-1. The
distance in Y is the minimum over the 24 lifts.

Both levels are Schreier graphs of the anchored 4×4×4 group under the 189 syllables.
They use the exact OBTM or BTM syllable costs, with the model code of EXP_004.

The program checks itself in two ways:

* the action is checked against full-state replay on 600,000 random steps;
* the corner-permutation quotient must have exactly 5040 states.

For every radius `D` the program computes exactly:

* the sphere and ball sizes of X and Y;
* the multiplicity histogram `m_y(D) = #{lifts of y within D}`;
* the number of lifts attaining `d_Y(y)`;
* the independent-lift prediction per corner fiber: `Σ_p C(24,4)·(1 − (1 − q_p)^{24})`,
  where `q_p` is the fraction of the fiber-`p` labeled states within D.

`analyze_toy.py` reads the histograms and computes exactly the dispersion index and the
LP bound `V_r(K)` of CLAUDE_PROOF_003 Theorem 3 from the exact binomial moments
`S_1..S_r`. The LP uses the exact rational simplex of `exp013_moment_bounds`.

## Files

* `toy.cpp`: the BFS and the census. Usage: `toy OBTM|BTM COLOUR`. It needs 1.3 GB of
  RAM and about 12 min on 4 cores.
* `analyze_toy.py`: the exact moment and LP analysis. Usage:
  `python3 analyze_toy.py toy_output.txt 5,6,7,8`.
* `toy_obtm_c1.txt`: the full OBTM output for colour 1.
* `toy_obtm_c1_lp.txt`: its analysis.
* `toy_btm_c1.txt` and `toy_btm_c1_lp.txt`: the same for BTM. That run took 15.5 min
  wall time, 23 min CPU, and shared the machine with other jobs.

## Results: OBTM, colour 1

| D | ball X | ball Y | ball X/\|Y\| (μ) | covered | Poisson `1−e^{−μ}` | independent lifts per corner fiber |
|---|---|---|---|---|---|---|
| 5 | 1,340,857 | 1,075,891 | 0.0250 | 0.02009 | 0.02473 | 0.02435 |
| 6 | 17,343,052 | 10,987,149 | 0.3238 | 0.20516 | 0.27663 | 0.26082 |
| 7 | 179,761,021 | 45,752,845 | 3.3566 | 0.85431 | 0.96515 | 0.93839 |
| 8 | 921,033,139 | 53,554,592 | 17.198 | 1 − 8.4·10⁻⁶ | 1 − 3.4·10⁻⁸ | > 1 − 10⁻⁹ (prints 53555040.0) |
| 9 | 1,284,859,257 | 53,555,040 (all) | 23.99 | 1 | 1 | 1 |

* The labeled eccentricity is 10 and the coloured eccentricity is 9.
* At D = 8 there are 448 uncovered coloured states. Every one of them has 23 or 24 of
  its 24 lifts at distance exactly 9.

**Dispersion and LP results**, from `analyze_toy.py`, exact:

| D | mean m | Var/Mean (Poisson 1; binomial ≤ 1) | uncovered: actual / Poisson | first r with `V_r(24) < 1` | `V_r(24)` for r = 5, 7, 9, 12 | truth |
|---|---|---|---|---|---|---|
| 5 | 0.025 | 1.54 | 1.005 | 1 (μ < 1) | — | 0.0201 |
| 6 | 0.324 | 1.89 | 1.099 | 1 (μ < 1) | — | 0.2052 |
| 7 | 3.357 | 2.27 | 4.18 | **5** | 0.9464, 0.8804, 0.8629, 0.8552 | 0.8543 |
| 8 | 17.20 | 0.83 | 246 | **17** (cap 24 needed; with cap 60, `V_8 = 1`) | 1, 1, 1, 1 | 0.9999916 |

## Results: BTM, colour 1

| D | ball X | ball Y | μ | covered | Poisson | independent lifts per corner fiber | Var/Mean | first r with `V_r(24) < 1` |
|---|---|---|---|---|---|---|---|---|
| 4 | 539,285 | 347,253 | 0.0101 | 0.00648 | 0.01002 | 0.00817 | 2.29 | 1 (μ < 1) |
| 5 | 9,583,921 | 4,181,609 | 0.179 | 0.0781 | 0.1639 | 0.0973 | 4.39 | 1 (μ < 1) |
| 6 | 121,119,846 | 26,409,906 | 2.262 | 0.4931 | 0.8958 | 0.5612 | **7.00** | **3** (`V_3` = 0.941, `V_5` = 0.632, `V_12` = 0.496) |
| 7 | 733,175,386 | 52,708,357 | 13.69 | 0.98419 | 1 − 1.1·10⁻⁶ | 0.99567 | 4.24 | **10** (cap 24); none for r ≤ 8 with cap 60 |
| 8 | 1,279,205,460 | 53,555,040 (all) | 23.89 | 1 | 1 | 1 | 0.012 | — |

* The labeled eccentricity is 9 and the coloured eccentricity is 8.
* At D = 7, the uncovered fraction is 1.58%:
  * 14,000 times the Poisson prediction;
  * 3.6 times the per-fiber independent prediction.
* μ = 2.26 at D = 6 is numerically the OBTM-35 canonical-word ratio. μ = 13.7 at D = 7 is
  close to the BTM-30 best-fiber estimate of 12.5–17.8. In this toy, over-dispersion is so
  strong that the coloured ball at μ = 2.26 covers only 49%.

## Conclusions (toy only)

1. **The independent-lift (random-coset) model is not quantitatively accurate here.**
   * OBTM: it underestimates the uncovered fraction by a factor of 2.4 per corner fiber,
     or 4.2 in the global Poisson form, at D = 7, and by 250 or more at D = 8.
   * BTM: the factors are 3.6 per fiber and 14,000 in Poisson form at D = 7. The
   multiplicities are over-dispersed: lift distances are positively correlated. The
   direction is "more states far away than the model predicts".
2. **Moment certificates need many exact moments.**
   * OBTM: order ≥ 5 where the coloured ball covers 85%, matching the Poisson-model
     analysis of CLAUDE_PROOF_003 §5.1. Near saturation it needs order 17 *and* the true
     cap.
   * BTM: order 3 at 49% coverage, and order 10 at 98.4% coverage, again with the true
     cap.

   The real problem has no useful cap, because `|H| ≈ 10⁸`. Stronger over-dispersion
   lowers the order needed, but only when the support deficit is large.
3. **Transfer to the 4×4×4 is unproven.** The toy has fibers of 24 instead of `|H|` and a
   diameter of 10. Its X level is itself a quotient. Its correlations come partly from
   the shared corner state, which the per-fiber prediction removes, and partly from
   centre geometry.

## Consequences

* CLAUDE_CONJ_005's numbers should be read as **model figures with unknown error**. In the
  toy, the true far fraction is larger than the model predicts, by a factor of 2–250.
* The qualitative conclusion of CLAUDE_BARRIER_001 is not changed: counting certificates
  need information about generic coincidences.
* The toy is evidence, not proof, that over-dispersion *helps* moment certificates. At
  D = 7, five moments certify a 5.4% uncovered fraction. But it does not remove the need
  to know those moments.
