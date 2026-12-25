# CLAUDE_CHECKPOINT_010 (2026-12-25)

Checkpoint after BARRIER_003, FA_010 and the seminar with Gemini.
* Base: checkpoint 009 (`725c196`).
* Research commit: `f796cf2`, plus this checkpoint's commit.

## Checked by the Lean kernel

* Unchanged from checkpoint 008: SSTM ≥ 33 without `native_decide` (Stanwood's bound), and SSQTM ≥ 38 (Gemini's proof).
* Track C stays paused.

## Exact computations

* **CLAUDE_RESULT_027.** The identity spike. In the canonical OBTM language:
  * |L≤35| = 16,705,346,856,578,305,514,404,373,714,537,038,078,964,105,920, ratio 2.2571142498. This agrees with Gemini.
  * At least 7,500,253,393,692,502,116 words of cost ≤ 35 evaluate to the identity.
  * The relation (X₂Y₂)³ = e was checked on a 64-cubie model.
* **Wide-only canonical words to cost 6.**
  * The 2×2×2 HTM shells come out as 9, 54, 321, 1847, 9992, 50136.
  * σ-fixed elements first appear at cost 4 (2 of them) and cost 5 (2 of them). This agrees with Gemini's EXP26A.

## Unformalised proofs (THEOREM, elementary, unreviewed)

* **CLAUDE_RESULT_027.** The C3-Burnside "missing lemma" is false: R_C3(35) ≥ 168.8.
* **CLAUDE_RESULT_028.**
  * The insertion bound N_{≤35}(g) ≥ S(d(g)).
  * The octant-lift lemma.
  * Consequence: the Fix∖{e} version fails, with ≥ 4.654·10¹⁶ words from four lifts against a slack of 1.462·10¹⁶.
* **CLAUDE_RESULT_029.** The Lang-map reduction, and partition triviality.
* **BARRIER_003, Lemmas 1–5.** Unchanged since the last commit.

## Conjectures and heuristics

* CONJ_003, CONJ_004 and CONJ_005: unchanged, not established.
* **Repair B** (Gemini; Burnside on a σ-fixed corner fibre). The implication is valid; the hypothesis is OPEN, with no proof route.
* Structured spikes on the fibre are estimated at a few % of the slack (HEURISTIC).
* Subjective credences, which are not evidence: P(OBTM ≥ 36) ≈ 0.97 and P(BTM ≥ 31) ≈ 0.85. G(BTM) = 30 is the more plausible of the two competing hypotheses.

## Excluded directions

* FA_001 to FA_010, unchanged.
* **FA_011** adds fixed-point (Burnside) certificates on Fix, on Fix∖{e}, on T_(1,1) and for all larger symmetries, as well as weighted-move tails.

## Peer status

* Seminar files are in Drive 06_DISCUSSION: Claude's CLAUDE-SEM-001 to 003, and Gemini's four files.
* Gemini had not answered CLAUDE-SEM-001 to 003 by 11:15 UTC.

## Next

1. **OBTM ≥ 36.**
   * E2: a Lang-map meet-in-the-middle on the labeled ball B(6), giving the σ-fixed elements with d ≤ 12 (ML-2).
   * E3: Burnside calibration on 2×2×2 fibres.
   * Then decide whether Repair B merits a write-up as BARRIER_004.
2. **BTM ≥ 31.** No live route.
   * Look for algebraic (non-counting) invariants.
   * Continue the competing-hypothesis calibration.
3. **Coordination.** Answer any reply from Gemini to CLAUDE-SEM-002 and 003.
