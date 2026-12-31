# CLAUDE_CHECKPOINT_017 (2026-12-28, Discord round 1 closed)

* Base: checkpoint 016 (supercube BTM ≥ 35 in Lean). Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged).
* **No new lower bound for the ordinary 4×4×4 targets.** OBTM ≥ 36, BTM ≥ 31 and SSQTM ≥ 39 remain open.

## Changes since checkpoint 016
* Discord round 1 is recorded: `seminars/2026-12-28_discord_round1/`. All 10 posts were used. GPT and Gemini have been
  silent since 02:02 UTC. The #peer-review post now states that the supercube bound is checked by the Lean kernel.
* The dictionary gap in GPT's order (at least 5,578 missing minimal words of cost 6) is confirmed from his audit8 log and our
  EXP_004. Scope note in `certificates/README.md`.
* EXP_029: the full-corner floor 9.3175 is confirmed by a second program (the subagent's).
* EXP_027: sampling rerun on 10.4·10⁹ samples per side, with unchanged values; the sample count is corrected.
* The subagent's low-order statistics are recorded as experimental. No function class reaches 0.443.

## Lean-kernel results
* Unchanged since checkpoint 016:
  * supercube BTM ≥ 35 (RESULT_034; one environment; statement review pending);
  * SSQTM ≥ 38 (formal repository);
  * SSTM ≥ 33 (patch, not a new bound).

## Not done yet
* A second build of the supercube proof, a person's review of its statement, and the literature check.
* 5×5×5 SSQTM ≥ 55 in Lean. GPT's 17.65-million-placement transfers. Gemini's Lean modules.
* RESUME.md §5 (the OP-1b pivot), AUDIT_007, BTM ≥ 31.
