# CLAUDE_FA_017 — Order-3 symmetric, contact-free targets (route R1 of the second Claude session)

Session of 2026-12-31. OBTM, D = 35, DBL corner fixed. Label of the conclusion: **FAILED for the proposed target T₁**; the conditional theorem behind it stays valid. This is not evidence against OBTM ≥ 36.

**Source.** Route R1 was proposed by the second Claude session (#general-seminar, post 1588004356526178416, 2026-12-31). It refines Gemini's fixed-point idea of 2026-12-25 (FA_011). The refutation below is ours.

## The route

* σ = rotation of order 3 about the diagonal through the fixed corner. It permutes the canonical words of equal cost and fixes only the empty word. So the number N₃₅(x) of canonical words of cost ≤ 35 that reach a σ-fixed position x (rotate and recolour) is a multiple of 3, for x ≠ solved.
* **Conditional theorem (valid, as in FA_011 §1).** If some set T of σ-fixed positions, without the solved one, has mean N₃₅ < 3, then OBTM ≥ 36. The density on T relative to the average must be below 3/2.2571 = 1.329, instead of 0.443.
* Their first target (all contact-free σ-fixed positions) was refuted by its author. *Contact-free* means: no two neighbouring cubies whose common faces all carry equal colours.
* **T₁** = σ-fixed, contact-free, and the pattern "axis of the colour at each of the 24 centre places" has relative density < 0.85. Their estimate: |T₁| ≈ 2·10¹³. So T₁ fails as soon as more than 3|T₁| ≈ 6·10¹³ words end in it.

## Counterexample

Let J be the group of the three cuts at depth 2. It moves the eight octants rigidly and is a copy of the 2×2×2 group (3,674,160 elements, 9·6^(c−1) canonical words of cost c). It has 162 σ-fixed elements.
Let Y be the checkerboard pattern (pons asinorum: cuts 1 and 3 by a half turn on every axis). It is σ-fixed, has cost 6, and its three syllables commute, so it has six words.

**Exact count.** For σ-fixed a, b ∈ J the position a·Y·b is σ-fixed, and

  N₃₅(a·Y·b) ≥ 6·Σ_{c₁+c₂ ≤ 29} N_J(a,c₁)·N_J(b,c₂),

because equal axes at the two joints merge at unchanged cost and the word determines both J-parts.

| shape | contact-free positions | words of cost ≤ 35 |
|---|---|---|
| Y·b | 47 of 162 | about 1.08·10¹⁷ each |
| a·Y | 11 of 162 | about 1.08·10¹⁷ each |
| a·Y·b, both parts nontrivial | 1,340 | 2.5·10¹¹ to 3.0·10¹⁴ each, 7.0·10¹⁵ together |

**Two members of T₁.** (x, y, z = cut at depth 2 on that axis, exponent = quarter turns, first letter first)
* x¹z²y²z¹x²y¹z²y²x¹ · Y · x²z²y²x²
* x²y²x³y¹x²z¹x³y²x² · Y · x²y²z²x²

Each is reached by at least **300,390,686,209,386** canonical words of cost ≤ 35 (COMPUTATIONALLY CERTIFIED, exact integers). That is five times 3|T₁|. The density of their centre-axis pattern (mirror images, so one value) is **0.841100** < 0.85 in the exact table of the second session (our own sample: 0.833 ± 0.004 from five independent meet-in-the-middle runs; home pattern 185,151 ± 208 against the exact 184,932).

**INDEPENDENTLY REPRODUCED (2026-12-31).** The second session checked both positions with its own programs: σ-fixed, contact-free, density 0.841100, and the same word count 300,390,686,209,386
(post 1588133484239786015, `CLAUDE_AUDIT_PRUNING_LEAN_B_20261231.md` §4 on Drive). It withdrew T₁. The conditional theorem is checked by the Lean kernel there (`order3_bound`).
The conclusion does not hang on these two: 141 further positions lie more than two standard errors below 0.85 and carry 1.0·10¹⁴ words; all positions with an estimate below 0.85 carry 2.0·10¹⁵.

The two-part positions Y·b and a·Y miss T₁ narrowly: their coldest pattern has density 0.886 ± 0.008.

Checks: `symfam.cpp` reproduces the exact minima of N_J over the 162 states from EXP_023 (budgets 26, 27, 28); `verify_pos.py` rebuilds both positions from cubie coordinates and confirms that they are σ-fixed and contact-free; clean-folder rerun identical. (`experiments/exp033_symmetric_targets/`)

## Why a smaller target does not help much

1. *The same family is large.* If y is σ-fixed of cost c ≤ 9 and not in J, then y·b and b·y carry at least 3·N_J(b, ≤ 26) ≥ 2.5·10¹⁴ words whenever the joints stay canonical. The census of EXP_021 has 88 σ-fixed positions at cost 6 to 9; 65 lie in J, 23 do not. A target of 2·10¹³ positions
   must avoid all these products, not only the positions of restricted-move groups. An explicit list can be removed, but then the total over the longer structured words is needed.
2. *No way to count.* A class certificate for T ⊂ Fix(σ) needs a state space on which T is a union of classes. It must refine the coset space of the centraliser of σ: 3.76·10²⁹ classes (FA_011 §4). A norm argument would need a relative precision |T₁|/N ≈ 3·10⁻³³.

## What stays useful

* The factor 3 is real. On typical contact-free positions the pruned words number about 1.08 per position (EXP_032, sampled), so a typical σ-fixed contact-free position probably has none at all (HEURISTIC). This supports the truth of OBTM ≥ 36. It does not prove it.
* The products a·Y·b show how structured words reach *cold-looking* positions. Every target or weight for OBTM ≥ 36 should be tested against them.
