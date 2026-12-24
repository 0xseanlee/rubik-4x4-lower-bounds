# CURRENT_STATE (2026-12-24, at CLAUDE_CHECKPOINT_003)

* Scope: OBTM and BTM lower bounds only (owner override).
* Bounds in force:
  * OBTM ≥ 35 (Rokicki 2011, REPORTED BASELINE). Its counting step was
    re-derived exactly here: words ≤ 34 = 0.10887886·N.
  * BTM ≥ 30 (project candidate). Its finite computation is now
    INDEPENDENTLY REPRODUCED by a separately written exact engine (EXP_007).
* The Claude branch has proved **no new bound**.
* Session 2 results:
  * Exact census (EXP_007). The float gaps are confirmed exactly: OBTM 35 best
    fiber 2.24820399·F, BTM 30 best fiber 17.84381166·F. Wing-sign refinement
    gains nothing (FAILED).
  * Labeled-group ball (EXP_004): OBTM to weight 6, BTM to weight 5, exact,
    plus sampling of the next weight. The visible shells match Norskog through
    depth 4. New exact shells at OBTM 5–6 and BTM 5.
  * Minimal reducible words (EXP_005): 667,017 certificates, all verified by an
    independent Python model. CONJ_001 is certified.
  * Pruned growth (EXP_006): with relations to weight 6, OBTM still has 2.05·N
    words at 35. With relations to weight 5, BTM still has 44.8·N at 30, heuristically
    about 13.5·F in the best fiber (uniform-pruning assumption, not tested). Both FAILED.
* Assessment: the planned counting methods failed for both targets. That their
  extensions also fail is conjectural (CLAUDE_CONJ_003/004). An owner decision on further direction is requested
  (OPEN_PROBLEMS OP-1 item 3).
* Synchronization:
  * The branch `claude/laughing-noether-nt00ft` continues `a83cadb` (PR #1's
    head). PR #1 and its branch are untouched.
  * Drive was not used in session 2.
* Nothing is running.
* Full record: `checkpoints/CLAUDE_CHECKPOINT_003.md`.
