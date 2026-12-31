# CLAUDE_CHECKPOINT_007 — Backup checkpoint: classified state of all results (2026-12-25 UTC)

Supersedes CLAUDE_CHECKPOINT_006, which is kept. This checkpoint records the state at the owner's
"Research Checkpoint & Google Drive Backup" task. No research was advanced in this step.

## 1. Continuity

* Branch `claude/laughing-noether-nt00ft` of `0xseanlee/rubik-4x4-lower-bounds`.
  * The research state is that of commit `84c6f06` (CLAUDE_CHECKPOINT_006).
  * This checkpoint and `CLAUDE.md` (permanent backup rules) are added on top of it.
  * PR #2 is open and not merged.
* Formal repository `0xseanlee/rubik-4x4-formal-proofs`: branch `claude/laughing-noether-nt00ft` at
  `31d0b00`. PR #1 is open, mergeable, with CI "verify" successful. It is not merged.
* The Google Drive backup is `02_CLAUDE/CLAUDE_BACKUP_007_2026-12-25`. Its manifest lists the
  files, sizes and SHA-256 sums.
* Colab: the scan logs that existed only on the Colab runtime were copied into the backup archive
  and checked by SHA-256. No Colab job is running.

## 2. Lean-kernel-verified results

| Statement | Proof | Status |
|---|---|---|
| SSQTM God's number ≥ 38 | Gemini's Lean 4 proof, built and audited independently by Claude: no `sorry`, `admit`, `native_decide` or custom axioms; the model (cube, metric, fibres, final theorem) was reviewed separately | THEOREM (Lean kernel). Publication awaits the owner's approval of submission, merge, release and DOI |

The Claude branch has written no Lean proof of its own.

Results of others, quoted but not re-checked in Lean by us (REPORTED BASELINE):
* BTM ≥ 30 (Stanwood, kernel proof);
* SSTM ≥ 33 (Stanwood, Lean with `native_decide`);
* OBTM ≥ 35 (counting bound).

## 3. Exact computations (COMPUTATIONALLY CERTIFIED, not formalised)

| ID | Result |
|---|---|
| RESULT_001, 002, 009 | Corner fibres at OBTM 35 hold ≥ 2.24820399·F words; at BTM 30, ≥ 17.84381166·F. The wing-sign split gives no gain |
| RESULT_008 | OBTM words of cost ≤ 34: 0.10887886·N, independently reproduced |
| RESULT_007, 010, 011, 012 | Labeled-group shells and minimal reducible words. Pruned words: 2.0509·N (OBTM ≤ 35, relations to weight 6) and 44.769·N (BTM ≤ 30, relations to weight 5) |
| RESULT_014 | Centre-colour census of short relations |
| RESULT_016 | Exact LP optima for model moment inputs. The inputs themselves are heuristic |
| RESULT_017 | Exact toy collision testbed |
| RESULT_018 | Pattern-database maxima ≤ 11 |
| RESULT_020 | Smaller certificates for known bounds: BTM ≥ 30 with corner coset spaces of index 2,520 (two subgroups), 5,040, 5,670, 8,505 and 11,340; SSTM ≥ 33 with index 8,505, 17,010 and 21,870. These are exact integers, **not new bounds** |
| RESULT_023 | 2x2x2 calibration: exact distance distributions and coset averages |
| EXP_017 near miss | SSTM index 20,412, exact ratio 1.00047253: it fails |

## 4. Computations and proofs without a formal check

* RESULT_021, Stanwood's open problem 3, minimality: no subgroup of index < 2,520 proves BTM ≥ 30,
  and none of index < 8,505 proves SSTM ≥ 33.
  * Computed in double precision with margins of 0.39% and 6.5%.
  * Two enumerations, local and Colab, give the same value sets (identical MD5).
  * The completeness of the subgroup lists rests on GAP.
  * Not a proof; not in Lean.
* PROOF_001, 002, 003: elementary proofs (pruned language, wing-sign split, coset-collision
  inequalities). THEOREM (draft, unreviewed, not formalised).
* BARRIER_001, 002: analyses. They mix exact facts, measurements and heuristics, each labelled.

## 5. Conjectures and heuristic results

* CONJ_002: SSQTM ≤ 79 and OBQTM ≤ 82 — a conjecture, **not an upper bound**.
* CONJ_003, 004: no relation pruning, alone or with corner conditioning, reaches OBTM 36 or
  BTM 31. Strongly supported, not proved.
* CONJ_005: the random-coset heuristic (about 13% of positions beyond OBTM 35).
* EXPERIMENTAL EVIDENCE:
  * RESULT_013: shell estimates.
  * RESULT_015: non-uniform pruning.
  * RESULT_019: best OBTM coset ratio **1.752962**; below 1 would be needed.
  * RESULT_022: non-Young wing spaces.
* FA_008 §3: the extrapolation to about 10¹⁹ classes.
* HYP_001: G_OBTM = 35 and G_BTM = 30 are neither excluded nor confirmed. Calibration on solved
  puzzles is strong heuristic evidence against the first and moderate evidence against the second.
* Gemini's EXP16 claims: unverified, not used.

## 6. Excluded directions (FAILED, with reasons in `failed-approaches/`)

* FA_001 / FA_002: corner conditioning for OBTM 36 / BTM 31.
* FA_003: wing-sign refinement.
* FA_004 / FA_005: relation pruning for OBTM 36 / BTM 31.
* FA_006: short centre-colour relations.
* FA_007: explicit far-position search certificates.
* FA_008: colouring coset spaces of computable size for OBTM 36.
* FA_009: non-Young wing coset spaces for OBTM 36.

## 7. Open targets

* OPEN: OBTM ≥ 36, BTM ≥ 31, SSTM ≥ 34, SSQTM ≥ 39.
* Stanwood's open problem 4: kernel-only Lean proof of SSTM ≥ 33. OPEN; a plan exists.
* Any new bound needs an independent exact recount and a full Lean kernel proof before
  publication.
