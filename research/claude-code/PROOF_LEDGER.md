# PROOF_LEDGER — Claude branch

Statuses follow the Phase II directive: THEOREM, COMPUTATIONALLY CERTIFIED,
INDEPENDENTLY REPRODUCED, REPORTED BASELINE, EXPERIMENTAL EVIDENCE, CONJECTURE,
FAILED, OPEN.

| ID | Statement | Status | Assumptions / dependencies | Evidence |
|---|---|---|---|---|
| CLAUDE_PROOF_001 | Least words avoid every reducible factor (group equality) and every prefix-reducible prefix (visible equality); hence counts of the pruned language bound each corner fiber's ball | THEOREM (elementary, draft, unreviewed); Lemma 2 (same-axis products) machine-checked for all 3·64·64 pairs (session 2) | coverage lemma (PROOFS.md §2); `H` = center-label subgroup | `proofs/CLAUDE_PROOF_001_reduced_factor_covering.md`; `experiments/exp004_labeled_ball/verify_sticker.py` |
| CLAUDE_PROOF_002 | Each corner fiber splits into two wing-sign halves of size F/2; syllable `(0,c,b,a)` has wing sign `b+c`; refined deficits prove lower bounds | THEOREM (elementary, draft, unreviewed) | legality theorem (Bonzio–Loi–Peruzzi), wing distinguishability | `proofs/CLAUDE_PROOF_002_wing_sign_refinement.md` |
| CLAUDE_RESULT_001 | Corner-conditioned alternating-word counting cannot give OBTM ≥ 36: every fiber has ≥ 2.24820399·F words at budget 35 (exact minimum 4528763120106241033436570621285208146220) | COMPUTATIONALLY CERTIFIED (exact 192-bit, session 2; float EXP_001 agrees) | same word model as PROOFS.md | CLAUDE_EXP_007 (exact), CLAUDE_EXP_001 |
| CLAUDE_RESULT_002 | Same method for BTM ≥ 31 fails by factor 17.84381166 at budget 30 (exact minimum 35944423341970645522878379666040475206584) | COMPUTATIONALLY CERTIFIED (exact, session 2) | same | CLAUDE_EXP_007 (exact), CLAUDE_EXP_001 |
| CLAUDE_RESULT_003 | Repository BTM 30 / SSTM 33 integers re-execute byte-identically | REPORTED BASELINE, re-executed (same code; not independent; relabelled rev. 2) | project code | CLAUDE_EXP_002 |
| CLAUDE_CONJ_001 → **CLAUDE_RESULT_007** | The middle-block half turns `(0,2,2,0)` on two different axes commute in the labeled group, and these 3 commutations are the **only** minimal reducible BTM words of weight 2 | COMPUTATIONALLY CERTIFIED (session 2): the C++ enumeration finds exactly these 3; the separately written Python model verifies each equality on 96 labeled facelets; consistent with the hand derivation (OP-4) | sticker model | CLAUDE_EXP_004/005, CLAUDE_CERT_002 lines 1–3 |
| CLAUDE_CONJ_002 | Composing Drive exp29 stage 1+2 (25 / 26) with the repository's stage 3 (28 / 30) and 3×3 QTM 26 might give SSQTM ≤ 79, OBQTM ≤ 82 | **CONJECTURE — not an upper bound** (upper-bound work suspended) | premises P1–P5, crux P2: Drive stage-2b endpoints ⊆ repository E (cut bit) | `proofs/CLAUDE_CONJ_002_quarter_upper_composition.md` |
| CLAUDE_RESULT_003b | Repository BTM 29 integers (target 1007574467656414230685562627103782860668, minimum 835556408429374189280933103305520939928, 1650984 deficient fibers, global total) | INDEPENDENTLY REPRODUCED (separately written exact engine in this branch; same mathematical reduction; author had read census.cpp) | coverage lemma, legality theorem | CLAUDE_EXP_007 |
| CLAUDE_RESULT_008 | OBTM global count of alternating words of weight ≤ 34 is 805833872313470991564376490258261198847636160 < N (ratio 0.10887886): exact re-derivation of the counting step of OBTM ≥ 35 | INDEPENDENTLY REPRODUCED (C++ fiber sum and Python recurrence agree); the bound itself remains REPORTED BASELINE (Rokicki 2011) | coverage lemma, legality theorem | CLAUDE_EXP_007 |
| CLAUDE_RESULT_009 | Wing-sign refinement gives no gain: min over (u,s) of B(u,s)/(F/2) equals min B(u)/F to 9 digits (OBTM 35: 2.24820399; BTM 30: 17.84381166); minority share 0.500000000 in every fiber | COMPUTATIONALLY CERTIFIED (exact counts); **FAILED** as a method | CLAUDE_PROOF_002 | CLAUDE_EXP_007, FA_003 |
| CLAUDE_RESULT_010 | Labeled-group shells g_w and visible shells vis_w (OBTM w ≤ 6, BTM w ≤ 5) as tabulated in EXPERIMENT_LOG; vis_w equals Norskog's values through w = 4 | INDEPENDENTLY REPRODUCED for w ≤ 4 (C++ and Python); COMPUTATIONALLY CERTIFIED (exact keys, one implementation) for OBTM w = 5, 6 and BTM w = 5 | sticker model | CLAUDE_EXP_004 |
| CLAUDE_RESULT_011 | Minimal reducible words: OBTM 3, 226, 9305, 157943 at weights 3–6; BTM 3, 231, 13446, 486860 at weights 2–5; every listed relation holds in the labeled group | COMPUTATIONALLY CERTIFIED (each relation verified by an independent implementation; completeness from one enumeration) | sticker model | CLAUDE_EXP_005, CLAUDE_CERT_001/002 |
| CLAUDE_RESULT_012 | Relation pruning with all minimal reducible words to weight 6 (OBTM) / 5 (BTM) leaves 2.0509·N (OBTM, ≤ 35) and 44.769·N (BTM, ≤ 30) words; growth 20.66732 / 37.86187 | COMPUTATIONALLY CERTIFIED counts (exact integers; T_d = g_d checked for d ≤ W; all five totals reproduced by a separate Python automaton); growth rates are long double; **FAILED** as a method for OBTM 36 and BTM 31 | CLAUDE_PROOF_001 | CLAUDE_EXP_006, FA_004, FA_005 |
| CLAUDE_RESULT_013 | Next-shell estimates: OBTM g₇/g₆ = 20.65343 ± 0.00095, r₇ ≈ 1.63·10⁶; BTM g₆/g₅ = 37.77704 ± 0.00307, r₆ ≈ 9.78·10⁶ | EXPERIMENTAL EVIDENCE (sampling, 2·10⁶ exact tests each) | — | CLAUDE_EXP_004 sampling |
| CLAUDE_CONJ_003 | The anchored labeled-group ball of OBTM radius 35 has more than N elements, so pruning alternating words by labeled-group relations of *any* weight cannot prove OBTM ≥ 36 by global counting (corner conditioning adds < 0.4%) | CONJECTURE (extrapolation of shell deficits −0.26, −0.35, −0.37% at w = 5–7 and of per-weight relation densities 0.24, 0.20, 0.10%; would need ≈ −2.3% on average; weights ≥ 8 not measured) | — | CLAUDE_EXP_004/006 |
| CLAUDE_CONJ_004 | No computable extension of relation pruning (weights ≤ 6) combined with corner conditioning proves BTM ≥ 31 | CONJECTURE (heuristic ≈ 13–13.5·F in the best fiber versus the required < F, assuming pruning acts uniformly over fibers, which was not tested) | — | CLAUDE_EXP_004/006/007 |
| Baseline | OBTM G ≥ 35 (Rokicki 2011) | REPORTED BASELINE; counting step re-derived exactly (CLAUDE_RESULT_008) | coverage lemma, legality theorem | LITERATURE.md, CLAUDE_EXP_007 |
| Baseline | BTM G ≥ 30 (this project, candidate) | REPORTED BASELINE; its finite computation is now INDEPENDENTLY REPRODUCED in exact arithmetic (CLAUDE_RESULT_003b), in addition to the EXP_002 rerun. Human review and external replication still outstanding | legality theorem; coverage lemma; exact counts | PROOFS.md, CLAUDE_EXP_007 |

No new lower bound has been proved in this branch yet (as of session 2, CLAUDE_CHECKPOINT_003).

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
