# OPEN_PROBLEMS — BTM and OBTM lower bounds (priority override 2026-12-24)

Revised in round 4 (session 4, CLAUDE_CHECKPOINT_005). Entries record their status and
the evidence that settled them.

"FAILED" below refers to the specific method in its row. Failed short-relation
experiments do not show that longer or structurally different relations fail
(CLAUDE_BARRIER_002 §1.3).

## OP-1  OBTM G ≥ 36  (primary target, about 70% of effort) — OPEN; every method tried FAILED; barrier analysed

Current best: 35 (Rokicki 2011; its counting step was re-derived exactly here,
CLAUDE_RESULT_008).

| Method | Remaining factor at budget 35 (need < 1) | Evidence | Status |
|---|---:|---|---|
| canonical words, global | 2.25711425 | EXP_007 (exact) | — |
| + corner conditioning (best fiber) | 2.24820399 | EXP_007 (exact) | FAILED (FA_001) |
| + wing sign | 2.24820399 (balanced split) | EXP_007 (exact) | FAILED (FA_003) |
| + labeled-group relations, weight ≤ 6, global | 2.0509 | EXP_006 (exact) | FAILED (FA_004) |
| + relations of every weight (labeled ball itself) | ≈ 1.9–2.0 (extrapolated) | EXP_009 shells to weight 8 | FAILED (CONJ_003) |
| + centre-colour relations of weight ≤ 6, even with a colouring oracle | gain < 0.1% | EXP_010 (exact) | FAILED (FA_006) |
| moment certificates (Bonferroni / LP) on any covering family | need ≥ 5 exact binomial moments of generic coincidences (model inputs) | PROOF_003 (theorems), EXP_013 (exact LP) | no feasible input; OPEN as theory |
| explicit far position by PDB-guided search | ≥ 5.5·10³¹ nodes with `h_max = 11` | FA_007, EXP_014 (exact PDB maxima) | FAILED (FA_007) |
| colouring coset spaces, corner and wing frames (wings × centre colours, ≤ 1.8·10⁷ classes) | 1.763874 (best; Gemini's quotient reproduced) | EXP_016 (double precision) | FAILED (FA_008) |

**Barrier (CLAUDE_BARRIER_001).**
* Any certificate built from relations valid in the labeled group must count at least
  `|B_G(35)|` (THEOREM). The relation densities halve with each weight (0.243, 0.199,
  0.093, 0.047% at w = 5–8), and the shell ratio is almost stationary at 20.651. So by
  extrapolation `|B_G(35)| ≈ 2·N` (CONJ_003: a conjecture, strongly supported).
  Rigorous lower bounds on `|B_G(35)|` stay far below `N` (BARRIER_002 §2).
* The remaining collapse from about 2·N labeled elements to at most N positions
  would have to come from centre-colour coincidences. Short ones are negligible
  (EXP_010). In the random-coset heuristic, the decisive ones are generic elements
  of `H` of length about 70.
* The same heuristic predicts that OBTM ≥ 36 is **true**: about 13% of positions lie
  beyond 35, and the diameter is probably 37 (CLAUDE_CONJ_005).
  * In an exact toy (EXP_012) the heuristic *underestimates* far states by factors of
    2.4–250.
  * So the figure is a model figure with unknown error.

Remaining routes:

1. **Certify global coset coincidences**, i.e. give an upper bound on the number of
   `H`-cosets meeting `B_G(35)`.
   * PROOF_003 characterises what moment information would suffice: five binomial moments
     to about 1%.
   * It also shows that two moments never suffice, and that partner certificates need two
     certified partners for most elements of the ball.
   * No method is known to obtain these numbers. The question was posted to the peer
     discussion folder (Q_CLAUDE_001).
2. **A single hard position with a distance certificate ≥ 36.**
   * A search must examine every position within `35 − h_max` of it (FA_007).
   * With the best exact pattern-database maximum, 11, that is about 5·10³¹ nodes.
   * It is OPEN whether an admissible heuristic worth about 25 exists near some far
     position. That would bring the search to about 2·10¹³ nodes.
3. **A structured family of long relations**, recognisable by a finite automaton, whose
   collisions are not captured by the weight ≤ 8 census. This is OPEN, with no
   candidate. Families of conjugated short relations and left-subgroup orbits reduce to
   rules already measured (BARRIER_002 §3).

## OP-2  BTM G ≥ 31 (secondary target, about 30% of effort) — OPEN; every method tried FAILED

Current best: 30 (project candidate). Its finite computation is
INDEPENDENTLY REPRODUCED in exact arithmetic (CLAUDE_RESULT_003b).

| Method | Remaining factor at budget 30 | Evidence | Status |
|---|---:|---|---|
| canonical words, global | 59.25537994 | EXP_007 (exact) | — |
| + corner conditioning (best fiber) | 17.84381166 | EXP_007 (exact) | FAILED (FA_002) |
| + wing sign | 17.84381166 | EXP_007 (exact) | FAILED (FA_003) |
| + relations ≤ 5, global | 44.769 | EXP_006 (exact) | FAILED (FA_005) |
| + relations ≤ 5 in the best fiber | > 13.5 (the uniform estimate is a lower value; pruning is weaker in hard fibers) | EXP_006 × EXP_007, EXP_011 | FAILED (FA_005) |
| + relations ≤ 7 | relation densities 0.595, 0.305, 0.149% at w = 5–7 | EXP_009 | FAILED |
| + centre-colour relations ≤ 5 (prefix and interior) | prefix ≈ 1–2%; interior density ≤ 4·10⁻⁴ | EXP_009/010 | FAILED (FA_006) |

* The centre-colour direction requested by the owner was investigated in full
  (FA_006). Its potential falls short by about three orders of magnitude.
* The random-coset heuristic says BTM ≥ 31 is probably **true**.
  * In the model only about 10⁻⁶ of the best corner fiber lies beyond 30. The certificate
    classes analysed here cannot resolve a deficit that small (CLAUDE_BARRIER_001;
    PROOF_003 §5: no LP certificate with ≤ 9 moments; CONJ_005).
  * In the exact BTM toy at a comparable mean multiplicity (μ = 13.7), the uncovered
    fraction is 1.6%, against Poisson's 10⁻⁶. So the model may be far off (EXP_012).
  * An explicit far position needs ≥ 1.7·10³⁰ search nodes with `h_max = 11` (FA_007).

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
