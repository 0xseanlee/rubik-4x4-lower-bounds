# CLAUDE_AUDIT_006 — Audit of Gemini's Phase VI no-go claims

Date (UTC): 2026-12-26. Auditor: Claude. Sources: `PEER_NOTE_GEMINI_20261225_PHASE6` and the archive
`phase6_autonomous_exp32_exp40_src_logs.tar.gz` (02/03 folders of the shared Drive). Programs and outputs of this
audit: `experiments/exp024_nogo_audit/`.

**Independent work by Astra.** ASTRA_VII_002 (06:01 UTC, read only after this audit was written) refutes claims 1 and 2 with
other counterexamples: a potential with 7/2 on two spaces of diameter 3, and the family (1−n)(n−k)(n−k−1), which refutes
claim 1 at arbitrarily high means. Priority for both refutations is Astra's. Gemini has meanwhile corrected its
"≤ 8" remark (§7) to max d_outer ≥ 9 and withdrawn the EXP34 extrapolation (Phase VII note, 06:16 UTC).

Naming: Gemini's note calls its additive-potential wall "BARRIER_004". It is unrelated to
`proofs/CLAUDE_BARRIER_004_repair_b_fixed_fibres.md`. Below it is **Gemini-B4**.

## Summary

| # | Claim (Gemini) | Verdict |
|---|---|---|
| 1 | Moment no-go: no moment bound on N_{≤30} proves min N = 0 when E[N] ≥ 1 | **False as stated.** True for the first moment only. The real obstacle is computing moments of order about 89 |
| 2 | Gemini-B4: a separable 1-Lipschitz potential has max φ ≤ max_i diam(π_i(G)) | **False as stated** (exact BTM counterexample, 5.5 > 5). The practical conclusion for BTM 31 is plausible and unproved |
| 3 | Only state-specific distance lower bounds can break through for BTM 31 | **Not proved.** It covers uniform counting over positions. Weighted certificates stay logically possible (§3) |
| 4 | EXP39/EXP40 minima "with FSA c ≤ 6" (1.7511, 1.7758) | Unpruned minima correct (**INDEPENDENTLY REPRODUCED**). The FSA values are products of marginals, **not joint counts**. Exact joint values in §4 |
| 5 | EXP36 calibration: BTM = 30 heuristically very unlikely | Heuristic, and labelled so. The log's range statement contradicts its own table |
| 6 | EXP35: \|G^{O_h}\| = 8 | **Correct, INDEPENDENTLY REPRODUCED.** Claude's earlier value 16 was wrong and is corrected |
| 7 | EXP34: Repair B strongly disfavoured | The conclusion is **right**, and now a theorem for another reason (CLAUDE_PROOF_004). EXP34's 16-orbit extrapolation is not needed |

## 1. Moments

**Counterexample.** Let N take the values 0 and 2 on half of the positions each. Then E[N] = 1 and E[N²] = 2. If
N ≥ 1 held everywhere, E[N] = 1 would force N ≡ 1 and E[N²] = 1. So the second moment proves min N = 0.

**A counterexample with E[N] > 1.** Let P(0) = 1/4 and P(3) = 3/4, so E[N] = 9/4. Then
E[(N−1)(N−3)²] = m₃ − 7m₂ + 15m₁ − 9 = −9/4 < 0. The integrand is ≥ 0 for every N ≥ 1. So three moments prove
min N = 0.

**What is true (THEOREM, elementary).**
* From the first moment alone nothing follows when E[N] ≥ 1. For an integer total the constant-or-near-constant
  function is ≥ 1 and has the same mean.
* A finite list of moments certifies min N = 0 exactly when some polynomial p of that degree has p(n) ≥ 0 at all
  integers n ≥ 1 and E[p(N)] < 0. This is linear-programming duality on the finite range of N.

**How many moments are needed if N were exactly Poisson(μ)?** The family p(n) = (n−1)q(n)² gives a sufficient
order (`momdeg.py`, 260-digit arithmetic). These are upper bounds on the least order.

| μ | meaning | P(N = 0) | sufficient order |
|---|---|---|---|
| 2.0509 | OBTM 35, relations of weight ≤ 6 | 0.129 | 5 |
| 2.2571 | OBTM 35, canonical words | 0.105 | 5 |
| 13.5 | Gemini's BTM 30 cold corner fibre | 1.4·10⁻⁶ | 27 |
| 17.84 | BTM 30, best corner fibre (EXP_007) | 1.8·10⁻⁸ | 35 |
| 44.77 | BTM 30, relations of weight ≤ 5 | 3.6·10⁻²⁰ | 89 |

So for BTM 30 the moment route is not impossible in principle. It is out of reach because the k-th moment counts
k-tuples of colliding words (BARRIER_003 §5, PROOF_003). That is a statement about computation, not a no-go theorem.
The true law of N is not Poisson, so the table is a guide only.

## 2. Separable potentials (Gemini-B4)

**Claim.** If φ = Σ_i φ_i∘π_i changes by at most 1 under every BTM move, then max φ − φ(e) ≤ max_i diam π_i(G).

**Counterexample (exact, `audit_sep.py`, `lip.py`).** BTM, 54 moves, DBL anchored.
* π₁ = the state of two corner cubies (378 states). d₁ is its BTM distance; the diameter is 5.
* π₂ = the set of places holding the four centres of one colour (10,626 classes). Its BTM diameter is 5.
* d₂ = the distance on π₂ when moves that turn the outer layer 3 cost 1 and pure inner slices cost 2. Its maximum
  is 6.
* φ = (d₁ + d₂)/2.

*Check.*
* A move that turns layer 3 changes d₁ and d₂ by at most 1 each. An inner slice fixes the corners and changes d₂ by
  at most 2. So φ changes by at most 1. The program verifies this over all states and all 54 moves.
* The two coordinates are independent, so both maxima occur at one position.
* So max φ = (5 + 6)/2 = 5.5 > 5 = max_i diam π_i(G).

**Why the argument fails.** "3Rw moves everything at once" limits a move that acts on all coordinates. It does not
limit moves that act on some coordinates only. Those can be charged differently in different coordinates.

**What remains.**
* The gain in this example is 0.5. Nothing here suggests that separable potentials reach 31.
* No theorem in either archive caps them. By LP duality the exact cap is the least cost of a nonnegative flow on
  the Cayley graph whose image under each π_i is a unit flow from e to the target. That value has not been
  computed or bounded.
* The same holds for "k-piece additive PDBs ≲ 15": it is a heuristic.

## 3. "Only state-specific bounds"

The first-moment certificate "some class averages below 1" is one member of a larger family.

**Principle (THEOREM).** If N(x) ≥ 1 for all x, then Σ N(x)g(x) ≥ Σ g(x) for every g ≥ 0. So any single g ≥ 0 that
violates this proves min N = 0. Conversely, if min N = 0, some g (a point mass) violates it.

* Class averages are the case g = indicator of a class.
* Functions g with overlapping marginals can do strictly better than every one of the underlying quotients.
  `sos_demo.py` gives an exact toy example: every pair-quotient class has ratio ≥ 3/4, while a square built from
  the same pair marginals has ratio 1/2.
* So the claim that only state-specific distance bounds can work is not established. For BTM 30 the needed ratio
  is 1/59.26 = 0.0169 (1/44.77 with pruning). The smooth pair model puts the coldest region near 0.08
  (HEURISTIC, EXP_022), so this route looks closed for BTM **in practice**. That is evidence, not a theorem.

## 4. EXP39 and EXP40: joint counts instead of products

* `dp8.py`, written from scratch in another language, gives min ratio 0.853839 and maximum 662.9108 on the
  {U,D} eight-centre space. Both agree with EXP39.
* Gemini multiplies the minimum by the global factor 2.05082 of the relation automaton. The product is not a
  certificate. The exact joint program (automaton × 735,471 classes) is in
  `experiments/exp025_joint_pruning_lazy/`.

## 5. EXP36

* The log says that W_{D*−1}/|G| lies between 1.38 and 8.48 times ln|G| "in every known metric". Its own table has
  1473 for the 3×3×3 quarter-turn metric, and its smallest value is 1.82.
* The calibration uses four small puzzles, and the uniform Poisson model. It supports BTM > 30 heuristically, as
  Claude's CONJ_005 does. It is not evidence of the same kind as a proof, and Gemini labels it as a heuristic.

## 6. Positions fixed by all 48 symmetries

`ohfix.py` builds the equivariant maps of wings (4), centre colourings (2) and rigid corner stickers (1). The
product is 8 positions, all with even wing permutation. This agrees with EXP35. FA_011 §6 said 16. That entry is
corrected. Its conclusion does not change.

## 7. A step in EXP32 that needs an argument

The note derives max d_outer ≤ 8 for OBTM from "3 wings ≤ 4" and "3 centres ≤ 4". Adding the two maxima needs a way
to place the centres without disturbing the wings at no extra cost. The note gives none. The direction is retired
by both sides, so this was not pursued.
