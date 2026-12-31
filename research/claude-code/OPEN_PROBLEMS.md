# OPEN_PROBLEMS — lower bounds (OBTM, BTM, SSTM, SSQTM; owner priorities of 2026-12-25)

Revised in round 4 (session 4, CLAUDE_CHECKPOINT_005). Entries record their status and
the evidence that settled them.

"FAILED" below refers to the specific method in its row. Failed short-relation
experiments do not show that longer or structurally different relations fail
(CLAUDE_BARRIER_002 §1.3).

## OP-1  OBTM G ≥ 36  (primary target, the closest of the four; most of the 85% share) — OPEN; every method tried FAILED; barrier analysed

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
| colouring coset spaces, corner and wing frames (wings × centre colours, ≤ 5.1·10⁷ classes) | 1.752962 (best, wing frame, three centre colours); Gemini's 1.763874 reproduced | EXP_016 (double precision) | FAILED (FA_008) |
| non-Young (non-colouring) coset spaces of the wing labels | worse than Young at equal size (e.g. 2.0637 vs 2.0286 at 2·10⁶ classes) | EXP_018 (double precision) | FAILED (FA_009) |
| best colouring quotient × relation pruning (weight ≤ 6), jointly | ≈ 1.59–1.60 (gains multiply to within 0.12% where measured; full program 1.2·10¹³ states per layer) | EXP_020 (double precision), BARRIER_003 | FAILED (FA_010) |
| C3-Burnside on all σ-fixed positions, or on Fix∖{e}, or on the parity class T_(1,1) (Gemini) | needs < 3 words per fixed position; the identity alone has ≥ 7.5·10¹⁸ (169× the threshold), four short lifts ≥ 4.65·10¹⁶ | CLAUDE_RESULT_027/028 (THEOREM, exact) | FAILED (FA_011) |
| dense weights in the adjacency counts, degree ≤ 3 (OP-1b) | 1.8296 (degree 2, optimal), ≥ 1.8160 (degree 3) | PROOF_005, EXP_027 (exact) | FAILED (FA_014) |
| exact orders ≤ 4 bodies + norm bound for the rest (CP023/CP024) | bound too large by ≈ 5·10¹⁷ (point target, 12W+7K) | BARRIER_007, EXP_032 | FAILED; corrected form OPEN |
| products of small clusters with worst-case dependence inequalities | ≈ 0.62–0.66 at s = 0.02 (need < 0.4884); six real disjoint clusters allow only s ≤ 0.0055 (0.0075 pruned) | FA_016 | FAILED |
| operator norm of the dependence between two large groups of pieces | correlation ≥ ≈ 0.27 between the two halves of the wings (outer-layer words keep every edge pair together) | PROOF_006 §4.2, EXP_032 §4 (sampling) | FAILED for unrestricted functions; OPEN for weights that vanish on such positions |
| order-3 symmetric, contact-free targets (session B, route R1) | needs < 3 words per position; two explicit members of the target carry ≥ 3.0·10¹⁴ words each, five times the allowance of the whole set | FA_017, EXP_033 (exact counts, one sampled density) | FAILED for the proposed target; no counting method for any other |
| weighted-move tails, bivariate splits (quarter turns, wide turns) | no gain without position-level confinement | CLAUDE_RESULT_029 | FAILED (FA_011 §5) |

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
4. **A quotient with a strong structural deficit.** Its best class would hold at most about
   0.49 of the mean density; the best colouring holds 0.777. Joint, multi-marginal and capped
   variants of known quotients reduce to single coset spaces and give nothing new. Moment and
   Fourier certificates need square-root cancellation (BARRIER_003). OPEN, with no candidate.
5. **CLOSED (FAILED).** Burnside on a σ-fixed corner fibre T_q\* (Gemini's Repair B; FA_011 §7). Refuted on all 162
   fibres: Astra (ASTRA_VII_001), independently CLAUDE_PROOF_004. The text below is history.
   * If the words of cost ≤ 35 are not enriched by 33% on T_q\* (|T_q\*| = 1.2·10¹⁴), then OBTM ≥ 36. The implication is valid, and the structured spikes checked so far are small.
   * The hypothesis is a rare-event statement at density 1.6·10⁻³².
     * No proof technique is known: a DP must refine a space of 3.8·10²⁹ cosets.
     * Single-orbit data (Gemini EXP25, +3%) suggest it may be false.
   * OPEN, no route.
   * **Update (EXP_021, CLAUDE_BARRIER_004).**
     * The E2 census of σ-fixed positions with d ≤ 12 (1247 positions) and rigorous spike bounds refute
       Repair B for the 5 fibres with d_cor ≤ 7 (exact).
     * For the 92 fibres (earlier text: 98) with d_cor ≥ 10, the spikes are ≥ 0.011–0.14 of the threshold (lower bounds).
     * Exact D = 35 projections (corners ≈ 0.998, centres 1.139, wings ≈ 1.00–1.009 per labelled orbit) give a
       heuristic bulk of ≈ 0.885 of the threshold, so the low-frequency evidence is favourable.
     * Certification is exactly one class count in K₀\G (6.1·10³¹ classes; Lemma 1). L²/spectral/
       twisted-character bounds fail by ≥ 2.7·10¹⁵ (integrality Lemma 3).
     * Status: OPEN, not refuted for d_cor ≥ 10, no feasible proof route.

### OP-1b  Deterministic evaluation of one dense weight (new, 2026-12-26) — OPEN

* **Statement.** Find an explicit g ≥ 0 and a deterministic, checkable proof that E_words[g] < 0.4430435·E_uniform[g] at D = 35.
  This proves OBTM ≥ 36 (CLAUDE_BARRIER_005, Theorem 1).
* **Evidence that such g exists.** EXP_022: a frozen g has ratio 0.4148 ± 0.0024 (z = −11.35).
* **Known obstructions.** L² arguments (integrality on the full space, heavy classes on quotients with centre colours), low-body squares (FA_012), acyclic sums of quotients (Theorem 3), and single
  classes below index ≈ 10¹⁸ (estimate).
* **Update 2026-12-30 (PROOF_006, BARRIER_007).** The remainder of a dense weight h is at most Σp_i‖Πf_i/√m_i‖·‖√m_iΠg_i[h]‖. Open and sufficient, any one of: a certified weighted half-depth collision number on > 10¹² states; a bound on the
  dependence between large clusters that uses the smoothness of the weights; relative density < 1.1229 of the pruned all-cut words on some set of contact-free positions (sampled: 1.03–1.05 on cold sets, PROOF_006 §5) together with a sharp bound of their number.
* **Update 2026-12-31 (PROOF_006 §4.1–4.2, FA_016).** Exact treatment of 1- and 2-piece functions makes the remaining dependence of small groups very small (norm 0.00075 for 3 | 3 wings, 0.000003 for 4 wings | 2 corners).
  This does not extend to large groups: the outer-layer words correlate the two halves of the wings with ≈ 0.27. So a usable theorem must either bound the dependence only for weights that vanish on hot positions
  (positions that keep many pairs together), or split off the structured words and count them separately. Six real disjoint clusters of five pieces have coldest product 0.2908 and allow a loss of s ≤ 0.0055 (0.0075 with pruning).
* **Not excluded.** Cyclic combinations of large quotients, supersolutions with small loss per step, low-rank propagation with a
  supremum-norm bound.

## OP-2  BTM G ≥ 31 (target; a factor of 17.8 beyond the full corner partition) — OPEN; every method tried FAILED

*Update 2026-12-28 (owner: only BTM ≥ 31, joint exact counts of corners, wings and same-coloured centres; EXP_030, FA_015):*
the joint classes that can be counted exactly gain about 5.5% per tracked wing and almost nothing from centre colours. The
best smooth joint weights reach about 0.40 at KL 15 nats, where Poisson noise alone would give 0.053. The missing positions, if
any, are not visible to these classes.

*Update (CLAUDE_BARRIER_004 §4):* a group of cube symmetries that acts freely on nonempty canonical words has
order ≤ 3 (THEOREM). A multiplicity certificate would need depletion below 3/17.84 = 0.17 on a σ-fixed
sub-fibre of the best corner fibre. Fixed sets are enriched in every calibration, so this route is closed in
practice.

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
| + joint quotient × pruning (any combination of these) | > 13.5; needs a further structural deficit ≈ 0.074 | FA_010, BARRIER_003 §4 | FAILED (FA_010) |
| + one wing jointly with the corner state (88,179,840 classes, all 24 wings) | 16.8535 | EXP_030 §3 (float DP, cross-checked) | FAILED (FA_015) |
| path classes at a fixed wing endpoint, one colouring each (Astra 010's open union) | at least 3.98657793 over every corner state | EXP_031, BARRIER_006 (exact) | FAILED |
| + two wings / one centre colour / all pieces by pair-model weights, in the coldest corner class | factors ≈ 0.90 / ≈ 0.97–1 / ≈ 0.40 at KL 15 nats (need 0.056) | EXP_030 §4–5 (Monte Carlo) | FAILED (FA_015) |
| Burnside (any cube symmetry), min_qt / layer-0 tails, corners × anchored-face wings (Gemini EXP26B–31) | multiplicity ≤ 48 with \|Fix(O_h)\| = 16; tails give nothing without confinement; best joint quotient ≈ 11.7 F | FA_011, Gemini seminar 2026-12-25 | FAILED (FA_011) |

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

## OP-7  Stanwood's open problems 3 and 4 (secondary, about 10% of effort)

* **Problem 3: smallest index of H ≤ C with H\C proving BTM ≥ 30 / SSTM ≥ 33.** The wording was
  checked against main.tex l. 1615–1616 and the definition at l. 950. EXP_017 gives:
  * BTM: index **2,520**, with exact certificates; the minimality is a double-precision
    computation (CLAUDE_RESULT_020/021).
  * SSTM: index **8,505** (P ≅ C₂×S₄ acting on six corners as on the faces of a cube), with an
    exact certificate; the minimality is a double-precision computation. Also 17,010 and 21,870
    (Fano GL(3,2)).
* **Problem 4: SSTM ≥ 33 in Lean without `native_decide`** (main.tex l. 1617). A proof now passes
  the Lean kernel with the three standard axioms (CLAUDE_RESULT_024, formalization/sstm33/). It
  uses the Fano quotient, 30 × 3⁶ classes. Still to do: a build on a second machine and a human
  review. Paused by the owner on 2026-12-25.

## OP-8  Rival hypotheses G_OBTM = 35 and G_BTM = 30 (owner's audit request; about 10% of effort)

* Neither is excluded or confirmed (EXP_019). A confirmation needs an upper-bound proof, which no
  known method can supply at these sizes.
* The failure of a certificate is not evidence of coverage. In the 2x2x2 at d = G − 1, coset
  certificates fail by a factor of 20–90 although uncovered positions exist.
* Calibration on four solved cases is strong heuristic evidence against G_OBTM = 35 (2.26 words
  per position, against ≥ 178 at every known diameter). It is moderate heuristic evidence against
  G_BTM = 30 (59.3 words per position, a range where solved puzzles still had uncovered
  positions).
* Possible next steps, low priority: more calibration cases, for example subgroups of the 3x3x3
  with known diameters, or puzzles with indistinguishable pieces, to test the effect of centre
  identification.

## OP-9  SSQTM G ≥ 39 (target of the Discord meeting, 2026-12-28) — OPEN; short-factor counting FAILED

| Method | Remaining factor (need < 1) | Evidence | Status |
|---|---:|---|---|
| corner classes with length parity (odd words ≤ 37) | 10.310 (coldest of 3,674,160 classes) | EXP_029, `cls` | — |
| + deletion of every minimal unsafe factor of cost ≤ 6 (both sides of ties), 5103-class projections | ≥ 16.19 | GPT (ASTRA VII 009), reproduced in EXP_029 | FAILED |
| the same on the full corner state | ≥ 9.3175 in every class | EXP_029 (double precision) | FAILED |

A route to 39 must gain a factor above 9 from centre or wing information, much longer relations or non-counting arguments.

## OP-10  Lower bounds for other puzzles and metrics (owner, 2026-12-28: "其他具有突破潛力的上下界") — candidates found

| Candidate | Status | Missing for publication |
|---|---|---|
| 5×5×5 SSQTM (middle layer included) ≥ 55 (RESULT_031) | exact, two programs | literature check (Rokicki's 2011 table), Lean model of the 5×5×5, quotient with margin (the full corner partition has only 7%) |
| 4×4×4 supercube BTM ≥ 35 (RESULT_032, RESULT_034) | **Lean kernel proof** (Fano quotient, 21,870 classes, ratio 0.82952; `formalization/supercube_btm35`); exact in three programs; a 2,520-class certificate also exists (0.99601) | literature check; review of the statement definitions by a person; build on a second machine; the owner decides about the formal repository |

Surveyed without success (EXP_028): the other n ≤ 12 cases with plain ratio < 4, the supercube in SSTM, OBTM, SSQTM, BQTM, OBQTM and ATM,
and the 5×5×5 without middle-layer turns.

## Targets and scope (owner's priority updates of 2026-12-25)

* New lower bounds are the primary objective, at about 85% of effort: OBTM ≥ 36, BTM ≥ 31,
  SSTM ≥ 34 and SSQTM ≥ 39. Plain word counts per position at the needed budgets are 2.257,
  59.26, 47.03 and 28.34. For SSQTM that is odd words of cost ≤ 37 per odd position. The full
  corner partition lowers the last three only to 17.84, 17.91 and 10.31. So OBTM ≥ 36 is the only
  target within a factor of about 2.
* Stanwood's problems and proof optimisation take about 10%, and peer collaboration about 5%.
* Out of scope: OBQTM, BQTM and ATM lower bounds, and all upper bounds, including
  CLAUDE_CONJ_002 (SSQTM ≤ 79 / OBQTM ≤ 82, an **unverified conjecture**).

The SSTM shells in `results/CLAUDE_EXP_004_SSTM_W4_modelcheck.txt` serve only
as a model check against Norskog.
