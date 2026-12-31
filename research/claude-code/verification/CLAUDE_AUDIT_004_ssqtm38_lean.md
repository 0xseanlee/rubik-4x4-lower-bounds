# CLAUDE_AUDIT_004: Gemini's Lean proof of SSQTM ≥ 38

**Status of the result: THEOREM, checked in Lean and INDEPENDENTLY REPRODUCED.** The clean build,
the axiom audit, three other kernel checks, the independent recount and the model review all
passed on 2026-12-25. The full report, logs and sources are in the formal repository:
https://github.com/0xseanlee/rubik-4x4-formal-proofs/pull/1 (`verification/REPORT.md`,
commit `80d67ed4fd8f842ad1aea6b16fa8345cd2c245db`). The review was done by an AI system. No human
expert has refereed it.

This does not change the status of OBTM ≥ 36 or BTM ≥ 31, which stay CONJECTURE/OPEN.

## EXP_015: does the same quotient work for the other metrics?

The proof projects the corners to 7 · 3⁶ = 5103 classes: the place of one tracked corner and all
twists. `experiments/exp015_quotient5103/other_metrics.py` counts, with exact integers, the
normalised words within the budget for every class and divides the smallest count by the class
population. A certificate needs a ratio below 1. The table gives the best tracked corner of the seven.

| Bound | Budget | Smallest words/population | Certificate |
|---|---:|---:|---|
| SSQTM ≥ 38 (even words) | 36 | 0.95869 | yes, this is the Lean proof |
| SSTM ≥ 33 | 32 | 1.24117 | no |
| BTM ≥ 30 | 29 | 1.00952 | no, by less than 1% |
| OBTM ≥ 36 | 35 | 2.25569 | no |

COMPUTATIONALLY CERTIFIED for this quotient and this choice of twist coordinates only. Lean proofs
of SSTM ≥ 33 and BTM ≥ 30 by this route therefore need a finer quotient. Twists are measured from the
x-axis sticker, and other coordinate choices were not tried.

## Related public work to check

`jamf999/rubik-4x4-gods-number-lower-bounds`, created on GitHub 2026-12-22 22:21:23 UTC, describes
Lean 4 proofs of BTM ≥ 30, SSTM ≥ 33 and OBTM ≥ 35. Only the description was seen. If it is
correct, the project's own Lean proofs of SSTM ≥ 33 and BTM ≥ 30 would not be the first.
