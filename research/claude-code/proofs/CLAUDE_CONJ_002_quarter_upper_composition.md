# CLAUDE_CONJ_002 — Possible composition SSQTM ≤ 79 and OBQTM ≤ 82

**Status: CONJECTURE. This is an unverified composition of two separately
conditional chains. It is NOT an established upper bound and must not be cited
as one.**
Recorded 2026-12-24 for preservation only. Upper-bound research is suspended by
the owner's priority override (BTM/OBTM lower bounds only). Nothing here was
computed by the Claude branch.

## The arithmetic

| Metric | Stage 1+2 to the stage-3 entry (Drive exp29) | Stage 3: entry to legal collapse T (repository) | 3×3 face QTM | Total |
|---|---:|---:|---:|---:|
| SSQTM | 25 | 28 | 26 | **79** |
| OBQTM | 26 | 30 | 26 | **82** |

For comparison, the two chains on their own give the following conditional
totals:
* Drive Proof 11 gives SSQTM 81 = 25 + 2·15 + 26 and OBQTM 84 = 26 + 2·16 + 26.
* The repository gives SSQTM 82 = 19 + 9 + 28 + 26 and OBQTM 85 = 29 + 30 + 26.

The conjecture takes Drive's shorter stage 1+2. It then takes the repository's
stage 3, which is cheaper than doubling Rokicki's SSTM/OBTM stage-3 diameters
because of the one-outer-quarter lemma: a stage-3 word with ≥ 2 quarters costs
≤ 2B − 2, and one with ≤ 1 quarter costs ≤ 26 (SSQTM) or ≤ 27 (OBQTM).

## Premises: none verified by this branch

* **P1 (Drive stage 1+2).** Every legal position reaches Drive's stage-2b target
  within 25 SSQTM / 26 OBQTM. Source: Drive `10_Certified_Audit_…` and
  `exp29_all_metrics_certified.log` (Condition A/B junction argument
  `D1 + D2 − 2`). The Drive documents label this “unconditionally proven”. The
  Claude branch has **not** reviewed `exp29_certified_multipath_prover.cpp` or
  the junction argument, and has not rerun them.
* **P2 (interface; the crux).** Every endpoint of P1 lies in the repository's
  signed entrance E (`solver/bt49/SEVEN.md`). E requires all of the following in
  some proper entry frame:
  * aligned center axes and one of the 12 allowed distinguished four-subsets;
  * the LOW cut;
  * cut bit zero (even partner permutation);
  * even wing permutation.

  Drive's stage-2b target, as described in Drive Proof 11 §1, is
  `wing_mask == orb0` and `rl_mask ∈ rl12`, after a stage enforcing even 24-wing
  parity. The sources read do not show that it enforces the cut bit. Drive
  Proof 11 §2 itself states that PLL-parity elimination (`sgn π_E = sgn π_K`)
  is *not* forced by even wing parity and leaves its full-cube bounds
  conditional on it. **If any P1 endpoint lies outside E, the composition fails.**
* **P3 (repository stage 3).** These premises are listed in `QUARTER-TURNS.md`:
  T within 15 single-layer H3 moves from every E for SSQTM (Byun); T within 16
  outer-block H3 moves from every E for OBQTM (Byun/Lv). Each also needs the
  repository's finite one-outer-quarter certificate.
* **P4.** The 3×3 face QTM diameter is 26 (Rokicki–Davidson 2014; external).
* **P5.** The frame conventions match between Drive's R/L-distinguished
  axis and the repository's x axis, with proper rotations free between stages.

## What would settle it

1. Check P2 directly. Compute whether Drive's stage-2b target set is contained
   in E, e.g. by testing the cut-bit condition on the target states or by
   finding a counterexample. A counterexample would refute this composition.
   It would leave both original chains as they are, each still conditional.
2. Independently review and rerun exp29 for P1.
3. P3 and P4 are external and remain conditional in every version.

No further work on this is planned while the owner's priority override is in
force.
