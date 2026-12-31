# CLAUDE_CHECKPOINT_018 (2026-12-28, BTM ≥ 31 only)

* Base: checkpoint 017. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged).
* Owner's directive (2026-12-28, verbatim): "停止 Supercube 延伸研究，保留 ≥35 的成果即可。回到普通六色 4×4×4，專攻 BTM ≥31，優先研究角塊、
  翼塊與同色中心塊的聯合精確計數證書。不得依賴貼紙獨立標記；與 Gemini 的 OBTM ≥36 研究分工，SSQTM 繼續暫停。" From the message before it:
  "不合併、不發布，完成後備份 Checkpoint 018。"
* **No new lower bound for the ordinary 4×4×4. BTM ≥ 31 is OPEN.**

## Changes since checkpoint 017
* **EXP_030** (joint counts of corners, wings and same-coloured centres at budget 30; six-colour positions only):
  * corner state × slot of one wing, 88,179,840 classes, deterministic DP in float with double accumulation, cross-checked to
    2.6·10⁻⁷ against the exact corner counts: minimum **16.8535** words per position, the same for all 24 wings;
  * inside the coldest corner class (Monte Carlo, exact samples of words): two wings ≈ 0.90; one centre colour ≈ 1 (within a few
    percent); all pieces by pair-model weights ≈ 0.51 at KL 8.6 nats and ≈ 0.40 at KL 14.6 nats;
  * the apparent collapse of the weighted ratio at large β is a sampling artefact (a uniform chain with the same block moves
    stalls in the same way);
  * Poisson noise alone would give 0.053 at KL 14.9 nats; the needed factor is 0.056 (0.074 with pruning).
* **FA_015:** joint corner/wing/centre class certificates for BTM ≥ 31 — FAILED.
* By-product (double precision): at budget 29 at least 7.84% of all positions need ≥ 30 block turns.
* **Errata:** BTM ≥ 30 and SSTM ≥ 33 were first announced by Lee (this repository, 17 December 2026); Stanwood gave the first
  complete Lean proofs and claims no priority for the numbers. OBTM ≥ 35 is in Rokicki's table (Lean proof by Stanwood).
  Corrected in six files; the Lean docstring in the SSTM-33 owner patch is left unchanged and the needed wording is recorded.
  Backup numbers in the Discord seminar record corrected.
* Supercube work stopped. The fresh second build of RESULT_034 was stopped at the redirect and did not finish.

## Lean-kernel results (unchanged)
* Supercube BTM ≥ 35 (RESULT_034; one environment; statement review pending).
* SSQTM ≥ 38 (formal repository). SSTM ≥ 33 without `native_decide` (patch; not a new bound).

## Exact computations
* Corner classes at budgets 27–30 (EXP_007, reproduced in EXP_030 §2).
* Corner × one wing (EXP_030 §3) is float, cross-checked, not in exact integers.

## Unformalised proofs, conjectures and heuristics
* Two-moment criterion v ≥ θ(1 + δ²/(1 − θ)) under coverage: derived by hand on 2026-12-28, not written up (now Gemini's
  OBTM area).
* Heuristic: the positions missed at budget 30, if any, behave like Poisson zeros; no smooth joint structure isolates them
  (EXP_030 §6). This favours BTM ≥ 31 but proves nothing.

## Excluded directions (do not repeat)
* Larger exact joint tables of corners × wings × centre colours (FA_015 §5).
* Pair-model weights at large β with block-move samplers.
* Earlier: FA_001–FA_014, BARRIER_001–005.

## Next
* RESUME.md §5: choose the next BTM ≥ 31 route after a feasibility estimate (explicit far position with distance proof, or a
  stronger word reduction). No counting route with a feasible class size is known.
