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
| CLAUDE_RESULT_003 | Repository BTM 30 / SSTM 33 integers re-execute byte-identically | REPORTED BASELINE, re-executed (same code; not independent; relabelled rev. 2) | project code | CLAUDE_EXP_002 |
| CLAUDE_CONJ_001 | The middle-block half turns `(0,2,2,0)` on two different axes commute in the labeled group; these 3 relations account exactly for the 3 BTM coincidences at depth 2 (2073 words, 2070 positions) | CONJECTURE (hand derivation; count agreement only) | — | derivation in OPEN_PROBLEMS.md OP-4; machine check pending |
| CLAUDE_CONJ_002 | Composing Drive exp29 stage 1+2 (25 / 26) with the repository's stage 3 (28 / 30) and 3×3 QTM 26 might give SSQTM ≤ 79, OBQTM ≤ 82 | **CONJECTURE — not an upper bound** (upper-bound work suspended) | premises P1–P5, crux P2: Drive stage-2b endpoints ⊆ repository E (cut bit) | `proofs/CLAUDE_CONJ_002_quarter_upper_composition.md` |
| Baseline | OBTM G ≥ 35 (Rokicki 2011) | REPORTED BASELINE; consistent with EXP_001 | | LITERATURE.md |
| Baseline | BTM G ≥ 30 (this project, candidate) | REPORTED BASELINE + EXP_001 float agreement + EXP_002 rerun | legality theorem; coverage lemma; exact counts | PROOFS.md |

No new lower bound has been proved in this branch yet.

## Errata (rev. 2, 2026-12-24; details in `verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`)

* E1. FA_002 rev. 1 claimed wing-sign refinement gains “at most 2×”. This is false:
  there is no a-priori cap (criterion `σ(u) < F/(2B(u))`). No ledger entry
  depended on it.
* E2. The growth-reduction percentages were mislabelled. The correct values are
  2.30% (OBTM) and 9.16% (BTM).
* E3. CLAUDE_RESULT_003 was relabelled. It is a re-execution, not an independent
  reproduction.
* E4/E5. Checkpoint 001's push and Drive statuses were inaccurate or stale when
  written. They are corrected in CLAUDE_CHECKPOINT_002.
* E6. CLAUDE_CONJ_002 is added as a conjecture only.
