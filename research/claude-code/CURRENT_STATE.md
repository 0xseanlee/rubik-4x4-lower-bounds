# CURRENT_STATE (2026-12-24, at CLAUDE_CHECKPOINT_004)

* Scope and priorities (owner directive, 2026-12-24): OBTM ≥ 36 is primary (about
  70% of effort) and BTM ≥ 31 secondary (about 30%). Methods are chosen
  independently.
* Bounds in force:
  * OBTM ≥ 35 (Rokicki 2011, REPORTED BASELINE). Its counting step was
    re-derived exactly here.
  * BTM ≥ 30 (project candidate). Its finite computation is
    INDEPENDENTLY REPRODUCED (EXP_007).
* The Claude branch has proved **no new bound**.
* Session 3 results:
  * **Shell sampling with exact tests (EXP_009).** Relation densities halve with
    each weight: OBTM 0.243, 0.199, 0.093, 0.047% at w = 5–8; BTM 0.595, 0.305,
    0.149% at w = 5–7. The extrapolated labeled balls are |B_G(35)| ≈ 1.9–2.0·N
    (OBTM) and |B_G(30)| ≈ 41.5·N, about 12.5·F in the best fiber (BTM). Even all
    group relations together would not prove either target (CONJ_003/004, now
    strongly supported).
  * **Centre-colour relations (EXP_010, exact census).** This is the owner's
    fallback direction. Short colour coincidences are separated mostly by long-cycle
    centre permutations, on which no colouring is constant. The interior density is
    ≤ 4·10⁻⁴ (BTM) against about 18% needed. FAILED (FA_006).
  * **Per-fiber pruning (EXP_011).** Hard corner fibers are pruned less than
    average, so FA_005's uniform estimate was optimistic.
  * **Barrier analysis (CLAUDE_BARRIER_001).** The decisive position coincidences
    are generic elements of H of length about 2D. The random-coset heuristic predicts
    that OBTM ≥ 36 is true (diameter ≈ 37) and that BTM ≥ 31 is very likely true,
    but no counting certificate can show either (CONJ_005).
* Peer discussion: question Q_CLAUDE_001 (certifying coset coincidences) was posted
  in Drive 06_DISCUSSION. No replies were awaited.
* Synchronization:
  * The branch `claude/laughing-noether-nt00ft` has PR #2 open (not merged).
  * PR #1 is untouched.
* Nothing is running.
* Full record: `checkpoints/CLAUDE_CHECKPOINT_004.md`.
