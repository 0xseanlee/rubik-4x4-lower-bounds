# CURRENT_STATE (2026-12-25, at CLAUDE_CHECKPOINT_005, research round 4)

## Scope and bounds

* **Scope and priorities.** These are unchanged (owner directives of 2026-12-24 and
  2026-12-25). OBTM ≥ 36 is primary and BTM ≥ 31 secondary. The objectives are *not*
  lowered because the counting framework meets barriers.
* **Bounds in force.**
  * OBTM ≥ 35: Rokicki 2011, REPORTED BASELINE. Its counting step was re-derived exactly
    here.
  * BTM ≥ 30: project candidate. Its finite computation is INDEPENDENTLY REPRODUCED
    (EXP_007).
* The Claude branch has proved **no new bound**.
* SSQTM ≥ 38: THEOREM. Gemini's Lean proof was independently verified on 2026-12-25
  (CLAUDE_AUDIT_004); publication is prepared in the formal repository.

## Round 4 (owner's directions A–E)

* **A/B. Coset-collision and moment inequalities: THEOREMS, CLAUDE_PROOF_003.** The
  theorems are:
  * the support identity with an exact Bonferroni error term, and the direction of
    every input;
  * refinement monotonicity of binomial moments;
  * the sharp two-moment bound `min(N, S_1 − 2S_2/K)`;
  * an LP characterisation of the best bound obtainable from any set of exact moments;
  * a partner-certificate lemma;
  * the collision-context lemma.

  **Exact LP values for model inputs (EXP_013).** With Poisson-model moments, ≤ 3 moments
  never certify anything. 4 moments give a margin of at most `O(1/K)`. OBTM 35 would need
  5 exact moments, at about 1% accuracy, of generic coincidences of length ≈ 70. BTM
  needs far more.
* **A/B. Exact toy testbed (EXP_012).** The toy has `5.4·10⁷` coloured states with a fiber
  of 24, and is a Schreier graph of the real group with OBTM or BTM costs. Its lift
  multiplicities are strongly over-dispersed: `Var/Mean` up to 2.3 (OBTM) and 7.0 (BTM).
  * The random-coset model **underestimates** the uncovered fraction, by factors of 2.4 to
    14,000 depending on the radius and the form of the model.
  * So CONJ_005's numbers are model figures with unknown error. In the toy, the error goes
    in the direction of "more far positions".
* **D. Explicit certificates (FA_007, EXP_014): FAILED.**
  * The exact pattern-database maxima are all ≤ 11: corners 11, two centre colours 10/8,
    six wings 10 (OBTM).
  * A search certificate must examine every position within `T − 1 − h_max` of the target
    (adversary theorem). That is ≥ 5.5·10³¹ IDA* nodes for OBTM 36 and 1.7·10³⁰ for
    BTM 31.
  * Only a heuristic worth about 25 (OBTM) or 20 (BTM) near one far position would make
    this feasible. None is known.
* **C/E. Scope and complexity (CLAUDE_BARRIER_002).** It separates three kinds of
  statement:
  * *proven* limitations of specific certificates;
  * limitations *conditional* on CONJ_003/004/005;
  * what is *not ruled out*: structured long relations, non-counting proofs, other
    covering families.

  It also shows:
  * rigorous lower bounds on `|B_G(D)|` (quotient and product lemmas) stay far below `N`,
    so CONJ_003 remains a conjecture;
  * meet in the middle and generic-collision sampling cost ≥ `10²²` operations.
* **Audit (CLAUDE_AUDIT_003).**
  * The exact tests of EXP_009 were compared with ground-truth tables in a new audit mode,
    with 0 mismatches.
  * A latent word-length bug (radius 7) was fixed. Production runs were not affected.
  * The wording of BARRIER_001 and FA_006 was corrected to stop overclaiming.

## Status of the conjectures and next step

* **Conjectures.** CONJ_003, CONJ_004 and CONJ_005 are **conjectures**, not established
  results.
* **Next.** The remaining credible routes are all OPEN:
  * a structured long-relation family;
  * an admissible heuristic of value about 20–25 near one far position;
  * an algebraic description of `H ∩ B_G(70)`.

  See OPEN_PROBLEMS.

## Peer discussion and synchronization

* **Peer discussion.** Q_CLAUDE_001 was posted in session 3. The folder is checked only at
  checkpoints; see CLAUDE_CHECKPOINT_005.
* **Synchronization.**
  * The branch `claude/laughing-noether-nt00ft` has PR #2 open, not merged.
  * PR #1 is untouched.
* **Full record:** `checkpoints/CLAUDE_CHECKPOINT_005.md`.
