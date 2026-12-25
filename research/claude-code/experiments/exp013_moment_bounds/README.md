# CLAUDE_EXP_013 — Exact LP bounds for moment certificates

Round 4, session 4 (2026-12-25), for directions A/B. This is the companion to
CLAUDE_PROOF_003 §3 and §5.

## Status

* The LP optima are **COMPUTATIONALLY CERTIFIED** for the stated inputs. They are computed
  in exact rational arithmetic: a two-phase simplex with Bland's rule, written for this
  experiment because no exact LP solver is installed.
* The inputs are Poisson-model moments `s_k = μ^k/k!`. That is the random-coset heuristic
  CLAUDE_CONJ_005, so these inputs are **heuristic**.

A first version used a floating-point LP solver (scipy HiGHS). Its values at order ≥ 7
were numerically unreliable: one exceeded a valid Bonferroni bound. They were discarded.
Only exact values are reported.

## Files

* `moment_lp.py` prints a table for each μ:
  * the Bonferroni truncations `U_r`;
  * the exact LP optimum `V_r(K)` for caps K = 40 and 80, with r ≤ 9;
  * the accuracy with which every `S_k` must be known for `U_r < N`.

  Output: `moment_lp_output.txt`.
* `partner_requirement.py` prints:
  * exact fractions: `V_5 = 8/9` and `V_4 = 1 − 2/(3K)` at μ = 2, and `V_3 = 1`;
  * `V_r` for the pruned-word and canonical-word ratios;
  * the partner-certificate requirement of PROOF_003 Lemma 4.1.

  Output: `partner_requirement_output.txt`.
* Run time is under 1 minute.

## Inputs used

| μ | meaning |
|---|---|
| 2.0 | `\|B_G(35)\|/N` (OBTM), extrapolated, CONJ_003 |
| 2.050926 | relation-pruned words of weight ≤ 35 per position (OBTM), exact count from EXP_006 |
| 2.25711425 | canonical words of weight ≤ 35 per position (OBTM), exact count from EXP_007 |
| 12.5 | BTM best corner fiber at radius 30, extrapolated labeled ball, CONJ_004 |
| 17.84381166 | BTM best corner fiber, canonical words, exact count from EXP_007 |

## Main numbers

The main numbers are in CLAUDE_PROOF_003 §5:

* OBTM needs order 5, with a margin of 8–11% and about 1% accuracy in every moment;
* r ≤ 3 never suffices;
* BTM gets nothing up to order 9.

The same LP applied to the *exact* toy moments is in `../exp012_collision_toy`.
