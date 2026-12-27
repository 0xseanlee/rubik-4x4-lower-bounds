# CLAUDE_CHECKPOINT_014 (2026-12-27, OP-1b: one exact dense weight)

* Base: checkpoint 013. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged).
* **No new lower bound is claimed.** OBTM ≥ 36 and BTM ≥ 31 remain open. How to resume: `RESUME.md`.

## Checked by the Lean kernel
* Unchanged since checkpoint 011. No certificate succeeded in this round, so nothing new was formalised.

## Exact computations (EXP_027)
* All 55 sums of products of ≤ 3 adjacency counts at D = 35. Checks: exhaustive enumeration of all words for D = 3..6 (220 comparisons,
  0 mismatches) and, for the 15 products of two, a second method at D = 35 (15 of 15 agree).
* Weight g = (107 − s)(108 − s)/2, s = 14 n_cw + 12 n_dd + 4 n_cc + 5(n_wc1 + n_wc2):
  * Σ_w g = 11478552051746564696417246382705482662288467528720
  * Σ_x g = 6273670572854351903103852883561521610752000000000
  * quotient 1.8296389519. A proof of OBTM ≥ 36 needs a quotient < 1. **The inequality fails as a certificate.**

## Unformalised proofs (elementary, unreviewed)
* PROOF_005 Theorem 1 (the values above) and Theorem 2: no nonnegative polynomial of degree ≤ 2 in the five counts has a ratio below
  0.8106098095 (attained); for degree 3 the infimum is in [0.8045723645, 0.8049756603]. Dual certificates use 54 explicit legal positions.

## Statistical evidence (not proofs)
* 6.4·10⁹ + 6.4·10⁹ samples: best ratios for degree 4, 5, 6 are 0.724, 0.716, 0.673. Coldest cells of the counts: 0.531 ± 0.005. So this family is not
  expected to reach 0.443.
* EXP_022 is unchanged: 0.4148 ± 0.0024 and 0.4185 ± 0.0039 (pooled z = −12.9). Evidence only.

## Conjectures and heuristics
* CONJ_003, 004, 005: unchanged, not established.
* ESTIMATE: exactly evaluable families reach the needed logarithmic gain (0.72 with pruning) only at about 10¹⁸–10²⁰ states.

## Excluded directions
* FA_001 to FA_014. New: weights in the adjacency counts (FA_014).

## Not done yet
* The pivot to a materially different certificate has not been run. Candidate: RESUME.md §5.
* AUDIT_007 (scope review of ASTRA_VII_008 and GEMINI_CHECKPOINT_010_FULL). Both were read; no scope error is confirmed so far.
* ASTRA_VII_009b.tar.gz (32.5 MB) could not be read: the Drive connector stops at 10 MB per file.
* BTM ≥ 31: no new result in this round.
