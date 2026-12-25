# CLAUDE_CHECKPOINT_005 — Research round 4: collision inequalities, exact toys, explicit certificates, scope of the barrier (2026-12-25 UTC)

Supersedes CLAUDE_CHECKPOINT_004, which is kept.

## 1. Continuity

* Continued from commit `9e51989` (CLAUDE_CHECKPOINT_004) on `claude/laughing-noether-nt00ft`.
* The owner's directive is "PHASE II — RESEARCH ROUND 4" (2026-12-25).
  * Targets kept: OBTM ≥ 36 (primary) and BTM ≥ 31 (secondary).
  * Allocation: A/B 40%, D 25%, C 20%, E 15%.
  * Audit EXP_009 and BARRIER_001.
  * Never describe CONJ_003/004/005 as established.
* PR #1 and PR #2 were not merged. Nothing outside `research/claude-code/` was modified.

## 2. Outcome

No new bound was proved. What was obtained:

| Item | Status | File |
|---|---|---|
| Coset-collision and moment inequalities. Bonferroni with exact error, proving the direction of every input. Refinement monotonicity. Sharp two-moment bound `min(N, S_1 − 2S_2/K)`. LP characterisation of all moment certificates. Partner certificates. Collision-context lemma | THEOREM (elementary, draft) | `proofs/CLAUDE_PROOF_003_collision_inequalities.md` |
| Exact LP values for model moments. OBTM 35 needs ≥ 5 exact moments (`V_5 = 8/9` at μ = 2; `V_{≤3} = 1`; `V_4 = 1 − 2/(3K)`). BTM: nothing for r ≤ 9 | COMPUTATIONALLY CERTIFIED for heuristic inputs | `experiments/exp013_moment_bounds/` |
| Exact toy collision testbed, OBTM and BTM. Multiplicities over-dispersed (Var/Mean up to 2.3 / 7.0). The random-coset model underestimates the uncovered fraction by 2.4–1.4·10⁴×. Exact-moment LP certifies first at r = 5, 17 and 10 | COMPUTATIONALLY CERTIFIED (toy); EXPERIMENTAL EVIDENCE (cube) | `experiments/exp012_collision_toy/` |
| Exact pattern-database maxima ≤ 11 (corners 11; 2 colours 10/8; 6 wings 10/9) | COMPUTATIONALLY CERTIFIED | `experiments/exp014_quotient_pdb/`, `results/CLAUDE_EXP_014_quotients.txt` |
| Explicit far position by search needs ≥ 5.5·10³¹ (OBTM) / 1.7·10³⁰ (BTM) nodes with `h_max = 11` | FAILED | `failed-approaches/FA_007_search_certificates.md` |
| Scope of the barrier (proven / conditional / not ruled out); quotient and product lemmas; meet-in-the-middle costs; left-orbit bound equals the prefix rule | ANALYSIS | `proofs/CLAUDE_BARRIER_002_scope_and_complexity.md` |
| EXP_009 audit (0 mismatches against ground truth); latent bug fixed; wording corrected | COMPUTATIONALLY CERTIFIED (audit, same code) | `verification/CLAUDE_AUDIT_003_exp009_audit.md` |

**Interpretation, labeled as such.**

* The heuristic prediction that both targets are true is unchanged.
* The toy evidence suggests the true fraction of far positions is *larger* than the
  random-coset model says.
* No certificate route analysed is feasible. The remaining routes are OPEN:
  * an admissible heuristic worth about 20–25 near one far position;
  * a structured long-relation family;
  * an algebraic description of `H ∩ B_G(70)`.

## 3. Verification performed

* **EXP_009 code review** (AUDIT_003 §1).
  * Soundness and completeness of `isLeast` (weight ≤ W+2) and `isVisLeast`.
  * Key completeness and lookup verification.
  * Unbiased sampling.
  * One latent bug, at radius 7, fixed. Production unaffected.
* **Ground-truth audit mode.**
  * OBTM radius 3: weight 4 exhaustive and weight 5 sampled (300,000), 0 mismatches.
  * BTM radius 2: weight 3 exhaustive (79,170) and weight 4 sampled (200,000 of
    3,017,088), 0 mismatches.
  * Every code path was exercised, including 2,193 both-ends peels and 965 two-peel
    visible witnesses.
* **Normal-mode regression.** Identical to the session-3 binary.
* **Move model.** The corner quotient reproduces the known 2×2×2 half-turn distribution.
* **Toy self-checks.** 600,000 action checks against full-state replay; all
  1,285,320,960 labeled states reached.
* **LP checks.** All values are exact rationals. A discarded float-LP attempt violated a
  Bonferroni bound, and this was detected. Every exact LP value respects:
  * `V ≥ truth`;
  * monotonicity in r and in K.
* **Wording audit** (AUDIT_003 §3). BARRIER_001, FA_006, OPEN_PROBLEMS, PROOF_LEDGER,
  RESEARCH_PLAN and CURRENT_STATE were corrected.

## 4. Peer discussion

* Drive 06_DISCUSSION was checked once at this checkpoint (2026-12-25). It contains only
  `Q_CLAUDE_001_coset_coincidence_certificates_2026-12-24`, Claude's own question. It has
  no comments and no replies.
* Q_CLAUDE_001 says "no forbidden-factor automaton … can see them". That is the
  overclaim corrected in BARRIER_001. Drive is append-only, so the document was not
  edited; BARRIER_002 §1 is the corrected statement.
* No new question was posted. Round 4 produced no new obstacle needing outside input
  beyond Q_CLAUDE_001.

## 5. Remaining verification gaps

* PROOF_003 and BARRIER_002 proofs are drafts by one author, not reviewed.
* EXP_012, EXP_013 and EXP_014 each have one implementation. EXP_014's corner case
  matches literature values. An independent re-implementation of the toy, for example in
  Python on a smaller toy, would upgrade it.
* The AUDIT_003 audit reuses the production code at smaller radii. It is not an
  independent reproduction of the EXP_009 estimates.
* The OP-6 items of OPEN_PROBLEMS still stand.

## 6. Next steps (all OPEN)

1. Look for *implicit* admissible heuristics with long distances near a chosen far
   position. A table of size ≤ `10¹⁰` cannot exceed about 12, so this must be a formula or
   invariant, not a table.
2. Find out whether the toys' over-dispersed collisions come from identifiable structure,
   such as shared non-centre state or short relabeling words. If so, test whether a
   comparable structure exists at the scale of the cube. This is the only lead toward a
   "forced collision" family.
3. Answer peer replies to Q_CLAUDE_001 if any arrive. Verify them independently before use.
4. Per the directive, no new resources go to short colour relations or uniform-pruning
   assumptions without new evidence.
