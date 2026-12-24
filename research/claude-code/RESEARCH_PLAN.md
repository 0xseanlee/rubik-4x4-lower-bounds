# RESEARCH_PLAN — Claude branch (revised 2026-12-24 after owner priority override; status updated in session 2)

## Status after session 3 (CLAUDE_CHECKPOINT_004)

Under the owner directive of 2026-12-24 (OBTM ≥ 36 about 70%, BTM ≥ 31 about 30%,
independent choice of methods):

* Phase 3′ was carried out.
  * The relation densities were measured to OBTM weight 8 and BTM weight 7
    (EXP_009).
  * The centre-colour fallback was evaluated exactly (EXP_010, FA_006).
  * The uniform-pruning assumption was tested on two corner quotients (EXP_011).
  * The resulting barrier is analysed in `proofs/CLAUDE_BARRIER_001_counting_barrier.md`.
* Conclusion: neither target is reachable by covering-word counting with labeled
  relations, corner fibers or short colour relations. The heuristic (CONJ_005) says
  both targets are true.
* Remaining directions (OPEN_PROBLEMS OP-1/OP-2), in order of plausibility:
  1. An upper bound on the number of H-cosets meeting a ball (peer question
     Q_CLAUDE_001).
  2. A structured family of long relations recognisable by an automaton.
  3. A rigorous lower bound for |B_G(35)|, which would turn the negative
     CONJ_003 into a theorem.

## Status after session 2 (CLAUDE_CHECKPOINT_003)

* Phase 1 (EXP_004–006) and Phase 2 (EXP_007; EXP_008 folded into EXP_007) are
  **done**.
* Phase 1's decision rule has fired: the pruned global count is *above* the
  population (exactly computed: OBTM 2.05×, BTM 44.8×), not 10% below it. Phase 3
  (exact big-integer pruned counts) is therefore **not** started.
* Phase 3′ applies. The negative results are documented in FA_003–FA_005, with
  CLAUDE_CONJ_003/004.
* The remaining open directions are listed in OPEN_PROBLEMS OP-1/OP-2. None is
  promising enough to start without an owner decision.

The original plan follows unchanged.


**Scope:** improve the strongest known lower bounds for **OBTM (35)** and
**BTM (30, project candidate)** on the visible 4×4×4 modulo proper rotations,
half turn = 1. All other metrics and all upper-bound work are suspended unless
directly useful for these two.

## Phase 1 — measure whether relation pruning can close the gaps (next session)

1. **EXP_004 labeled-group ball.** C++ BFS over syllable words in the anchored
   labeled group `G` (corners 7! · 3^6, wings 24!, labeled centers 24!; pack as
   three 64-bit words; exact key comparison, no hash-only equality). OBTM to
   weight 5, then 6; BTM to weight 4, then 5. Record per weight: number of words,
   number of distinct `G` elements, number of distinct *visible* positions
   (cross-check with Norskog: OBTM 11742, 243152; BTM 78649, 2973289).
   Independent check: a Python 96-sticker replay of a random sample of
   claimed equalities `ev(y) = ev(y')`.
2. **EXP_005 minimal reducible words.** From the ball, list minimal reducible
   words (every proper factor least). Produce a certificate file: each line
   `y | y' ` with weights; a separate verifier replays both on labeled stickers.
3. **EXP_006 growth of the pruned language.** Transfer matrix / DP on suffix
   states; report the growth rate and the global count at OBTM weight 35 and BTM
   weight 30 (floating point first). Decision rule: proceed to exact integers only
   if the floating estimate is below the population with margin ≥ 10%.

## Phase 2 — cheap refinements (can run in parallel)

4. **EXP_007 wing-sign split** (CLAUDE_PROOF_002): `(u,s)` states.
5. **EXP_008 exact OBTM integer table** (OP-5) — prerequisite for any OBTM claim.
6. Verify CLAUDE_CONJ_001 on the sticker model.

## Phase 3 — if Phase 1 is promising

7. Exact big-integer count of the pruned language, corner-conditioned for BTM
   (product of automaton and corner state; memory-bounded design required),
   global for OBTM.
8. Two independent implementations (C++ exact, Python exact or a different
   decomposition such as the split/meet-in-the-middle of `experiments/independent/meet.cpp`).
9. Proof write-up with complete dependency list; then request owner review.

## Phase 3′ — if Phase 1 shows the gap cannot be closed locally

Document the negative result with numbers (failed-approaches/), then evaluate
finer quotients with slow mixing for BTM, and multi-quotient counting
arguments for OBTM.

## Resource notes

15 GiB RAM, 4 cores, no swap: weight-6 OBTM ball (~1.1·10⁸ elements) is near
the limit; use open addressing with 32-byte entries and run with checkpoints.
