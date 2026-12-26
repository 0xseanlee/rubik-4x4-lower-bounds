# FA_002 — Corner-conditioned counting does not reach BTM ≥ 31

Status: FAILED (method insufficient), evidence CLAUDE_EXP_001 (floating point).
Revised 2026-12-24 (rev. 2): erratum below; the FAILED verdict is unchanged.

* At budget 30 the best fiber (rank 3225314 in the census encoding) receives
  17.844·F words; the average is 59.255·F. The project's BTM ≥ 30 used the
  deficit at budget 29 (best fiber 0.41479·F; rank 123080 gives 0.50019·F).
* A ≥ 17.844× reduction of the covering count in some fiber is required.
  Spread evenly over the 30 units of weight, the growth rate 38.2510 must fall
  by a factor 17.844^(1/30) = 1.10082, i.e. by **9.16%** (to ≤ 34.748).
  (Rev. 1 wrote “≈ 10.1% reduction”; 10.1% is the factor minus one, not the
  reduction. See CLAUDE_AUDIT_002.)
* Wing-sign refinement (CLAUDE_PROOF_002) has **no a-priori cap** on its gain.
  It succeeds at budget 30 exactly when some fiber `u` satisfies
  `min_s B_30(u,s) < F/2`. Writing `σ(u) = min_s B_30(u,s)/B_30(u)` for the
  minority share, this means `σ(u) < F/(2·B_30(u))`. That is ≤ 1/(2·17.844) =
  **2.80%** for every fiber, and attains 2.80% at the best fiber. Its status is
  OPEN (not yet measured; OPEN_PROBLEMS OP-3). It is expected to fail, because
  the sign should be near-balanced (σ ≈ 1/2) after ~30 mixing steps.

## Erratum to rev. 1 (2026-12-24)

**Original text (commits 7ec53f7, be0cf12):** “Wing-sign refinement alone can
gain at most 2× (CLAUDE_PROOF_002).”

**Why it is wrong.** The refined criterion compares each half-fiber count
`B(u,s)` with the half population `F/2`, not the full count with `F`. Since
`B(u,0)+B(u,1) = B(u)`, we have `min_s B(u,s) = σ(u)·B(u)` with
`0 ≤ σ(u) ≤ 1/2`. A fiber that fails the unrefined test (`B(u) ≥ F`) passes the
refined one iff `σ(u) < F/(2B(u))`. The *threshold* `B(u)/F` the method can
tolerate is therefore `1/(2σ(u))`. This equals 1 (no gain) for a balanced
split and is unbounded as `σ(u) → 0`. Nothing in CLAUDE_PROOF_002 bounds `σ`
away from 0. (Likely origin of the error: a balanced split halves both
sides of the comparison, `B/2` against `F/2`. That factor 2 cancels and is
not a bound on the gain.)

**Correct statement.** Wing-sign refinement proves BTM ≥ 31 iff some fiber has
minority share below `F/(2·B_30(u))` (≤ 2.80%). At fiber `u` the largest
tolerable `B(u)/F` is `1/(2σ(u))`, so there is no fixed cap. The same correction applies to
OBTM ≥ 36, where the threshold is 22.24% (CLAUDE_PROOF_002 §4, which was
already correct).

**Implications (audited in CLAUDE_AUDIT_002).**
1. The FAILED verdict of this file concerns corner conditioning alone and is
   unchanged. The numbers 17.844 and 59.255 come from CLAUDE_EXP_001 and do not
   depend on the erroneous sentence.
2. No proof, ledger entry or experiment cited the “2×” sentence. CLAUDE_PROOF_002
   and OPEN_PROBLEMS OP-1/OP-3 already used the correct threshold.
3. The only practical effect was to understate the value of the wing-sign test
   for BTM. OP-3 now lists both metrics explicitly.
