# CLAUDE_CHECKPOINT_016 (2026-12-28, supercube BTM ≥ 35 in Lean)

* Base: checkpoint 015. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged).
* **No new lower bound is claimed for the ordinary 4×4×4 targets.** OBTM ≥ 36, BTM ≥ 31 and SSQTM ≥ 39 remain open.

## Checked by the Lean kernel (new)
* **RESULT_034.** `Rubik4x4.lower_bound_supercube_BTM_35 : ∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s`.
  * This is the 4×4×4 supercube, every sticker labelled, in the block-turn metric. Lean 4.37.1.
  * Axioms: propext, Classical.choice, Quot.sound. No sorry, admit or native_decide.
  * Whole-closure audit passed. Clean build 3 min 29 s, peak 11.7 GB.
  * Files: `formalization/supercube_btm35/`, including an owner patch of 7 new files against cc01007.
  * Not yet done: a person's review of the statement definitions (`SuperCube.lean`), a second machine, and the
    literature check. Not merged into the formal repository, not published.
* Unchanged: SSQTM ≥ 38 (formal repository) and SSTM ≥ 33 (patch, not a new bound).

## Exact computations
* RESULT_031 (5×5×5 SSQTM ≥ 55, candidate): unchanged. Exact, two programs, not Lean.
* RESULT_032 (supercube BTM ≥ 35): now also certified by the Fano quotient. Its exact ratio is 0.82952 in the Lean
  conventions, and two programs agree.

## Peer review
* GPT's OBTM cap9 obstruction (≥ 1.00599 F) is correct for his stated 147,121-word dictionary. That dictionary is not
  complete for his own order: at least 5,578 minimal words of cost 6 are missing, by his audit8 counts against our
  EXP_004 shells, and his margin tolerates 4,620. CLAUDE_CERT_001 now carries a scope note.
* GPT's SSQTM-39 values are reproduced (EXP_029).

## Corrections
* EXP_022 p-values: see checkpoint 015.

## Not done yet
* The record of Discord round 1 (the subagent is still active).
* 5×5×5 SSQTM ≥ 55 in Lean would need a 5×5×5 model.
* RESUME.md §5 (the OP-1b pivot), AUDIT_007, BTM ≥ 31.
