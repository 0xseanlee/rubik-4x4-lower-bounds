# PROOF_LEDGER — Claude branch

Statuses follow the Phase II directive: THEOREM, COMPUTATIONALLY CERTIFIED,
INDEPENDENTLY REPRODUCED, REPORTED BASELINE, EXPERIMENTAL EVIDENCE, CONJECTURE,
FAILED, OPEN.

| ID | Statement | Status | Assumptions / dependencies | Evidence |
|---|---|---|---|---|
| CLAUDE_PROOF_001 | Least words avoid every reducible factor (group equality) and every prefix-reducible prefix (visible equality); hence counts of the pruned language bound each corner fiber's ball | THEOREM (elementary, draft, unreviewed) | coverage lemma (PROOFS.md §2); `H` = center-label subgroup | `proofs/CLAUDE_PROOF_001_reduced_factor_covering.md` |
| CLAUDE_PROOF_002 | Each corner fiber splits into two wing-sign halves of size F/2; syllable `(0,c,b,a)` has wing sign `b+c`; refined deficits prove lower bounds | THEOREM (elementary, draft, unreviewed) | legality theorem (Bonzio–Loi–Peruzzi), wing distinguishability | `proofs/CLAUDE_PROOF_002_wing_sign_refinement.md` |
| CLAUDE_RESULT_001 | Corner-conditioned alternating-word counting cannot give OBTM ≥ 36: every fiber has ≥ 2.2482·F words at budget 35 | EXPERIMENTAL EVIDENCE (floating point, margin ≫ rounding) | same word model as PROOFS.md | CLAUDE_EXP_001 |
| CLAUDE_RESULT_002 | Same method for BTM ≥ 31 fails by factor 17.844 at budget 30 | EXPERIMENTAL EVIDENCE | same | CLAUDE_EXP_001 |
| CLAUDE_RESULT_003 | Repository BTM 30 / SSTM 33 integers re-execute byte-identically | INDEPENDENTLY REPRODUCED (re-execution only) | project code | CLAUDE_EXP_002 |
| CLAUDE_CONJ_001 | The middle-block half turns `(0,2,2,0)` on two different axes commute in the labeled group; these 3 relations account exactly for the 3 BTM coincidences at depth 2 (2073 words, 2070 positions) | CONJECTURE (hand derivation; count agreement only) | — | derivation in OPEN_PROBLEMS.md OP-4; machine check pending |
| Baseline | OBTM G ≥ 35 (Rokicki 2011) | REPORTED BASELINE; consistent with EXP_001 | | LITERATURE.md |
| Baseline | BTM G ≥ 30 (this project, candidate) | REPORTED BASELINE + EXP_001 float agreement + EXP_002 rerun | legality theorem; coverage lemma; exact counts | PROOFS.md |

No new lower bound has been proved in this branch yet.
