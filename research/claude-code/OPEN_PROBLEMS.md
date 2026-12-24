# OPEN_PROBLEMS — BTM and OBTM lower bounds (priority override 2026-12-24)

Revised in session 2 (CLAUDE_CHECKPOINT_003). Entries record their status and the
evidence that settled them.

## OP-1  OBTM G ≥ 36  (immediate target) — OPEN; all planned methods FAILED

Current best: 35 (Rokicki 2011; its counting step was re-derived exactly here,
CLAUDE_RESULT_008).

| Method | Remaining factor at budget 35 (need < 1) | Evidence | Status |
|---|---:|---|---|
| canonical words, global | 2.25711425 | EXP_007 (exact) | — |
| + corner conditioning (best fiber) | 2.24820399 | EXP_007 (exact) | FAILED (FA_001) |
| + wing sign | 2.24820399 (balanced split) | EXP_007 (exact) | FAILED (FA_003) |
| + labeled-group relations, weight ≤ 6, global | 2.0509 | EXP_006 (exact) | FAILED (FA_004) |
| + relations, weight ≤ 7 (estimate) | ≈ 2.02 | EXP_004 sampling, extrapolated | FAILED (FA_004) |

The relation density per weight peaks at w = 5 (0.24%) and falls to 0.10% at
w = 7. The group shell deficit levels off at about −0.37%. CLAUDE_CONJ_003: even
all group relations together probably leave the labeled ball of radius 35 above N
(extrapolation, not proved). A proof of OBTM ≥ 36 therefore needs an idea outside "alternating words
modulo group relations, counted globally or per corner fiber". Candidates not yet
evaluated, none of them promising on current evidence:

1. **Colour-conditional (coset) relations in the interior.**
   * A relation `y' = y·h`, with `h` permuting centres, is usable at a point of a
     word iff the permuted slots hold equal colours there.
   * Exploiting it needs the DP state to carry centre colours. The full colour
     quotient has 3.2·10¹⁵ states; tracking one colour class has 10,626.
   * For OBTM the visible-only collapse is small (vis₆/g₆ = 0.99953), so the
     potential gain is small. **Not recommended for OBTM.**
2. **A single hard position with a distance certificate ≥ 36.** This would need a
   search to depth 35 with admissible heuristics. It is infeasible by any
   estimate here (branching ≈ 20.7).
3. **Owner decision requested.** On current evidence OBTM ≥ 36 is not reachable by
   this project's counting framework. The owner may wish to keep the override,
   redirect effort, or accept a documented negative result.

## OP-2  BTM G ≥ 31 — OPEN; all planned methods FAILED

Current best: 30 (project candidate). Its finite computation is now
INDEPENDENTLY REPRODUCED in exact arithmetic (CLAUDE_RESULT_003b).

| Method | Remaining factor at budget 30 | Evidence | Status |
|---|---:|---|---|
| canonical words, global | 59.25537994 | EXP_007 (exact) | — |
| + corner conditioning (best fiber) | 17.84381166 | EXP_007 (exact) | FAILED (FA_002) |
| + wing sign | 17.84381166 | EXP_007 (exact) | FAILED (FA_003) |
| + relations ≤ 5, global | 44.769 | EXP_006 | FAILED (FA_005) |
| + relations ≤ 5 in the best fiber (uniform-reduction assumption, not computed) | ≈ 13.5 | EXP_006 × EXP_007 | FAILED (FA_005) |
| + relations ≤ 6 (estimate) | ≈ 13 | EXP_004 sampling, extrapolated, same assumption | FAILED (FA_005) |

The relation densities peak at w = 4 (0.63%) and fall to 0.31% at w = 6. BTM's
visible-only collapse is large (vis₅/g₅ = 0.98968), but it is only usable at the
prefix or through colour-conditional relations (see OP-1 item 1). Its effect in the interior
of words was not measured. It would have to supply a factor of about 13.

## OP-3  Wing-sign split — CLOSED (FAILED, exact)

CLAUDE_EXP_007: the minority share is 0.500000000 in every fiber for OBTM 35 and
BTM 30, so there is no gain (FA_003).

## OP-4  Commuting middle-block relation — CLOSED (COMPUTATIONALLY CERTIFIED)

CLAUDE_CONJ_001 is now CLAUDE_RESULT_007. The hand derivation (kept below) agrees
with the machine result. The only minimal reducible BTM words of weight 2 are the
three commutations, each verified on 96 labeled facelets by the independent
Python model.

> Hand derivation (session 1): the x-middle-block half acts on pieces with
> x ∈ {1,2} as the 180° rotation about x, and likewise for y. A wing has two
> coordinates in {0,3}, so no wing lies in both blocks. The shared pieces are
> the 8 centres of the ±z faces, which both blocks map within themselves by
> commuting 180° rotations. Hence the two commute. In OBTM `(0,2,2,0)` costs 2,
> giving the 3 weight-4, length-2 minimal reducible words found in EXP_004.

## OP-5  Exact OBTM integer table — CLOSED

CLAUDE_EXP_007 gives exact per-fiber and global OBTM counts at budgets 33–36,
including the exact minimum fiber at 35.

## OP-6  Remaining verification gaps for what *was* computed

1. The completeness of the minimal-reducible lists and the shells g₅, g₆ (OBTM)
   and g₅ (BTM) rest on one C++ enumeration. A second enumeration (e.g. a
   different key, or a Python run restricted to one corner fiber) would upgrade
   them to INDEPENDENTLY REPRODUCED. Low priority, because the conclusions are
   negative with large margins.
2. EXP_007 is one exact implementation; the float EXP_001 agrees to all printed
   digits. A modular-arithmetic NumPy re-implementation is a cheap upgrade.
3. Human review of CLAUDE_PROOF_001/002. Lean is still not installed.

## Out of current scope (suspended by owner)

* SSTM, SSQTM, OBQTM, BQTM and ATM lower bounds.
* All upper bounds, including CLAUDE_CONJ_002 (SSQTM ≤ 79 / OBQTM ≤ 82, an
  **unverified conjecture**).
* Lean formalization (Lean not installed).

The SSTM shells in `results/CLAUDE_EXP_004_SSTM_W4_modelcheck.txt` serve only
as a model check against Norskog.
