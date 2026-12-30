# CLAUDE_CHECKPOINT_020 (2026-12-30, OBTM ≥ 36, after GEMINI_CHECKPOINT_025)

* Base: checkpoint 019. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged). Nothing published. No Colab.
* Owner's directives: Discord seminar round 2 (2026-12-28) and "【…OBTM≥36｜CP019→CP023】…直接攻克乘法累積量及高階餘項的嚴格上界，修正 CP024 譜界漏洞，並與 Gemini 在 Discord 交流結果。" (2026-12-29; full text in CURRENT_STATE).
* **No new lower bound. OBTM ≥ 36 is OPEN.**

## Theorems (elementary or computer-assisted, unreviewed, not in Lean)
* **Uniform sign rule** (PROOF_006, Theorem 1): T₃₅ ≥ −2.4·10⁻¹⁵ in every unitary representation; the generating function of the canonical words has only positive real poles in |z| < 0.14.
* **Decoupling identity** (Theorem 2): the error of a product over clusters is a sum of covariances over one common letter. Checked to 1.8·10⁻¹⁵.
* **Averaged bound for multiplicative cumulants** (Theorem 3): all cluster-crossing cumulants together, averaged over a target law, are at most one logarithm of an expectation. No factor |Q|.
* **Corrected split inequality** (BARRIER_007, Theorem 1): replaces the CP024 bound; dense weight h, positive model m, nine strata.
* **Information barrier** (BARRIER_007, Theorem 2): exact marginals of ≤ k pieces and positivity never bound a single position.

## Exact computations (double precision)
* Five pieces, orders ≤ 3 exact, coldest 10⁻³ of the states: true remainder 0.0022, weighted bound 0.0058, plain bound 0.0189.
* Maximal correlation between touching clusters: 0.0195 (3W|1K, 4W|1K), 0.0162 (3W|2K), 0.0208 (4W|centre slot), 0.0222 (3W|2 centre slots).
* Session B's audit of CP024, points 1–3: confirmed with own code. Point 4 not recomputed.

## Evidence (sampling)
* 43.07 % of the words of cost ≤ 35 cut all 108 solved contacts. No word of another kind can reach a contact-free position (PROOF_006, Proposition 6). On cold contact-free sets the pruned all-cut words have
  relative density 1.03–1.05 (needed < 1.1229), averaged over all contact-free positions 1.214 ± 0.019. The slack is about 7 %.

## Failed
* FA_016: correlation and Hölder inequalities between clusters.
* The exact DP over sets of uncut contacts (36 contacts) grows by ≈ 10 per unit of cost.
* Our own proposal in the seminar (post 3/10) to certify P(all cut) from S₁…S₄: too weak by about 20 %.
* Replacing the collision number by a maximum over starting positions: worse by a factor of 60 at four pieces.

## Correction
* The report to the owner at checkpoint 018 said that 30 block turns do not reach all positions. The correct statement is 29.

## Open, in order
1. A certified weighted half-depth collision number (or any substitute that uses the smoothness of the backward functions).
2. Equidistribution of the all-cut words on some set of contact-free positions (relative density < 1.12).
3. A sharp bound for the share of pruned words that cut all contacts (truth 0.3946, needed < 0.424). S₁…S₄ with a linear programme give only 0.5165.

## Do not repeat
* The verified wing–corner quotients 3W, 3W+1K, 4W+1K; exact orders ≤ 4 plus a norm bound; worst-case cluster inequalities; everything listed in checkpoints 018 and 019.
