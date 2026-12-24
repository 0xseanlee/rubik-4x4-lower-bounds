# CHANGELOG — Claude branch

## 2026-12-24
* Created `research/claude-code/` with the directive's required files and folders.
* ENVIRONMENT.md: actual environment audit.
* BASELINE_AUDIT.md (CLAUDE_AUDIT_001): exact BTM/OBTM definitions, OBTM cost
  table, baseline statuses, discrepancies D1–D5.
* CLAUDE_EXP_001 (float margins, 7 metrics), CLAUDE_EXP_002 (exact rerun of
  `experiments/verify.sh`, passed), CLAUDE_EXP_003 (exact shallow redundancy).
* CLAUDE_PROOF_001, CLAUDE_PROOF_002 drafts; CLAUDE_CONJ_001.
* Owner priority override recorded: OBTM/BTM lower bounds only.
* FA_001, FA_002 negative results.
* CLAUDE_CHECKPOINT_001 for migration to a new session.
* No existing repository file outside `research/claude-code/` was modified.

## 2026-12-24 (rev. 2, after push succeeded)
* The first push (13:00Z) was refused with HTTP 403. After the owner updated the
  GitHub App permissions it succeeded, and the remote HEAD was verified as
  `be0cf12`. PR #1 was opened (not merged).
* CLAUDE_AUDIT_002 errata (`verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`):
  * E1: FA_002's “at most 2×” wing-sign claim was false and is corrected with
    a proof.
  * E2: the growth-reduction percentages are corrected to 2.30% and 9.16%.
  * E3: the CLAUDE_EXP_002 status label is corrected.
  * E4/E5: the push and Drive statuses are corrected.
  * E6: CLAUDE_CONJ_002 (SSQTM ≤ 79 / OBQTM ≤ 82) is recorded as an unverified
    conjecture only.
* CLAUDE_CHECKPOINT_002 added. Checkpoint 001 is kept, with a superseded banner
  and its body unchanged.
* History preserved: the corrections are a new commit on top of `be0cf12`.

## 2026-12-24 (session 2, CLAUDE_CHECKPOINT_003)
* Migration:
  * The new managed branch `claude/laughing-noether-nt00ft` was fast-forwarded
    from `c905536` to the checkpoint-002 commit `a83cadb`.
  * The old branch `claude/exciting-meitner-npfw3n` and PR #1 were left
    untouched.
* CLAUDE_EXP_007 (exact corner × wing-sign census; it also supplies the exact
  OBTM table planned as EXP_008).
* CLAUDE_EXP_004 (exact labeled-group ball, sampling), CLAUDE_EXP_005
  (certificates CLAUDE_CERT_001/002 with independent verification) and
  CLAUDE_EXP_006 (pruned-language growth).
* FA_003 (wing sign), FA_004 (relation pruning, OBTM 36) and FA_005 (relation
  pruning, BTM 31) were added.
* PROOF_LEDGER:
  * CONJ_001 is certified;
  * RESULT_001/002 are now exact;
  * new results RESULT_003b and RESULT_008–013;
  * new conjectures CONJ_003/004.
* OPEN_PROBLEMS was rewritten with statuses: OP-3, OP-4 and OP-5 are closed and
  OP-6 is added. RESEARCH_PLAN has a status header.
* Noted: `experiments/independent/README.md` refers to `middle.cpp` and
  `results/middle.txt`, which are not in the repository. Nothing here depends on
  them.
* No file outside `research/claude-code/` was modified.
