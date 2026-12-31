# FA_003 — Wing-sign refinement does not help for OBTM ≥ 36 or BTM ≥ 31

Status: FAILED (method insufficient). Evidence: CLAUDE_EXP_007. This is an exact
192-bit integer census over the 7,348,320 states (corner configuration, wing
sign); no floating point enters the counts.

| Metric, budget | min over (u,s) of B(u,s) / (F/2) | min over u of B(u) / F | smallest minority share σ(u) | deficient half-fibers |
|---|---:|---:|---:|---:|
| OBTM 35 | 2.24820399 | 2.24820399 | 0.500000000 | 0 |
| BTM 30 | 17.84381166 | 17.84381166 | 0.500000000 | 0 |

(σ is printed to 9 decimals; the program computes it in long double.)

* CLAUDE_PROOF_002 gives no a-priori cap (FA_002 erratum E1). Its success
  criterion is a fiber with σ(u) < F/(2·B(u)), i.e. below 22.24% (OBTM 35) or
  2.80% (BTM 30).
* The measured split is balanced to at least 9 digits in **every** fiber. For
  example, at the repository target fiber at BTM 30 the two halves agree in
  their first 15 significant digits. The refinement therefore gains nothing; the
  refined minimum equals the unrefined one to the printed precision.
* Likely reason (not analysed further): the wing sign of a syllable is `(b+c) mod 2`. Many cost-1 and cost-2
  syllables flip it, so it mixes within a few syllables, independently of the
  corners.
* Do not retry at these budgets. The same exact run
  confirms the float gap figures of CLAUDE_EXP_001 (see FA_001, FA_002).
