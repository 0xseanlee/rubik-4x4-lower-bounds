# CLAUDE_CHECKPOINT_019 (2026-12-28, after ASTRA Checkpoint 010)

* Base: checkpoint 018. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged). Nothing published.
* Owner's directive (verbatim): "延續 Claude 018，讀 Astra Checkpoint 010 的 Coset010、capacity.py 與 radial.py。優先證明固定翼塊終態下所有 ≤30 步合法路徑的中心配色聯集存在缺口，或建立更強的
  嚴格字詞約簡。不要重算 FA_015；先估可行性，備份至 Drive，不合併、不發布。" Then: "已確認 Checkpoint 010 的舊成果，不必完整重跑。立即從尚未證明的翼塊終態聯集缺口接續，只驗證新的推導。"
* **No new lower bound. BTM ≥ 31 is OPEN. No gap was proved.**

## New theorem and exact computation
* **BARRIER_006.** Lemma 1: a gap follows if, for some corner state, the path classes give on average fewer than Z colourings per wing endpoint. Theorem 1 (exact integers, CRT):
  every corner state has at least 3.98657793 path classes per wing endpoint and colouring. So bounds on single classes can never prove a gap. A proof must identify coincidences
  between different classes (at least 74.9% of the classes at such an endpoint).
* Lemma 2: a sound word reduction proves a gap by counting only if it is almost a normal form for positions.
* Not checked in Lean and not reviewed by a second person.

## Evidence (Monte Carlo, EXP_031)
* The wing endpoints over the coldest corner state are nearly uniform. No structure beyond pairs is visible up to 6 wings.
* The coldest endpoints: about 6 words and 1.4 path classes per colouring (extrapolated).

## Heuristics
* Group relations of all lengths leave about 0.65 of the words. The remaining coincidences are between unrelated words.
* A gap very likely exists (about 10⁻⁵ of the colourings at an average endpoint, about 2% at the coldest). This is not a proof.

## Corrections
* EXP_030 README: "96.07%" at budget 28 is now "at least 96.06%" (found by Astra's audit).
* The report to the owner at checkpoint 018 said that 30 block turns do not reach all positions. The correct statement is 29. The repository text was right.

## Excluded directions (do not repeat)
* Capacity bounds for single path classes, heavy/light splitting, reductions by group relations or prefix colour rules at a fixed wing endpoint (BARRIER_006).
* FA_015 and earlier.

## Next
* RESUME.md §5: the owner decides whether BTM ≥ 31 is still worth resources.
