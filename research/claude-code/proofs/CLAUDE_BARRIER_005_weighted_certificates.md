# CLAUDE_BARRIER_005 — Weighted certificates: scope of the integrality barrier, and what a rigorous alternative costs

Session of 2026-12-26 (Phase VII, task 3: is there a rigorous alternative to the L²/integrality barrier?).

**Answer in short.**
* Yes in principle: any nonnegative weight g with too little word mass is a complete proof (§1).
* Such weights exist on *dense* sets, according to strong statistical evidence (§5, EXP_022).
* No route examined here evaluates one of them exactly at feasible cost (§§2–4, §6).
* So OBTM ≥ 36 is reduced to one *deterministic approximate-counting* problem with a tolerance of several
  percent. That reduction is rigorous. The count is OPEN.

Labels as in BARRIER_003. THEOREMs have elementary proofs written here, not reviewed by a second person. Data:
`experiments/exp022_cold_set_statistics/`.

**Notation.**
* N(x) is the number of canonical OBTM words of cost ≤ 35 reaching the position x.
* E_u is the uniform mean over the N positions, and E_w the uniform mean over the |L| words.
* ρ = |L|/N = 2.2571142498, θ = 1/ρ = 0.4430435….
* R(x) = N(x)/ρ is the density of the word measure, so E_w[g] = E_u[Rg].

## 1. The weighted principle (THEOREM)

**Theorem 1.** OBTM ≤ 35 holds if and only if E_w[g] ≥ θ·E_u[g] for every function g ≥ 0 on positions.

*Proof.* ≤ 35 means N(x) ≥ 1 for all x, that is R ≥ θ. Then E_u[(R−θ)g] ≥ 0 for g ≥ 0. Conversely take g = 1_x. ∎

**Theorem 2 (size of the uncovered set).** Let 0 ≤ g ≤ M, and let U be the set of positions at distance ≥ 36.
Then |U|/N ≥ (E_u[g] − ρE_w[g])/M.

*Proof.* Σ_x N(x)g(x) ≥ Σ_{x∉U} g(x) ≥ Σ_x g(x) − M|U|. Divide by N. ∎

So a single g with E_w[g]/E_u[g] < θ proves OBTM ≥ 36, and it also bounds the number of far positions from below.

* Class certificates are the case g = 1_class.
* BARRIER_003 (Corollary 3) shows that marginals of *independent* quotients give nothing if no class certifies. It
  concerns sets, that is, sums of nonnegative functions of single quotients.
* A nonnegative g whose separate terms change sign is not covered by that result. `exp024_nogo_audit/sos_demo.py`
  has an exact toy case: every pair class has ratio ≥ 3/4, and a square with the same pair marginals has 1/2.

## 2. Scope of Lemma 3 of BARRIER_004

Lemma 3 says that the variance of N is bounded below because N is an integer. An L² estimate must beat it.

**Precise form.** Split R = R_low + R_high, where the mean of R_low·g is known exactly. An L² argument bounds the rest
by ‖R_high‖₂·‖g‖₂. For g = 1_A with density p and exact low part ratio r, it certifies only if
‖R_high‖₂·√p ≤ (θ−r)·p, that is

  p ≥ V/(θ−r)², V = ‖R_high‖₂².

* **Thin sets are hopeless**, as BARRIER_004 found: p = 1.6·10⁻³².
* **Dense sets fail too (ESTIMATE).** If the smooth part ρR_low is spread modulo 1, integrality gives
  V ≥ 1/(12ρ²) = 0.0164. A Poisson law gives V = 1/ρ = 0.443.

  | ratio r of the low part on A | 0 | 0.1 | 0.2 | 0.3 | 0.4 |
  |---|---|---|---|---|---|
  | least density p, V = 0.0164 | 0.08 | 0.14 | 0.28 | 0.80 | 8.8 (impossible) |
  | least density p, V = 0.443 | 2.3 | 3.8 | 7.5 | 22 | 239 (all impossible) |

  The measured cold sets have r ≈ 0.4 at density about 10⁻³–10⁻⁴. They miss even the first row by a wide margin.
* **Conclusion.** For weights on the *full* position space, the barrier blocks every argument that treats R_high only
  through its L² norm, at any density. It does **not** block an argument in which g itself has no high part (§3), or an
  exact count (§4).

### Intermediate quotients: integrality is harmless, heavy classes are not

If g depends only on the class in a quotient Q with M equal classes, then only the projection R_Q matters. The integer
noise of R_Q has variance of order M/|L|. That is below 10⁻⁶ for M ≤ 10³⁹, so Lemma 3 does not apply there. (An earlier
version of this section overlooked this.) But another lower bound appears.

**Lemma (heavy classes).** If a set of words of mass s (as a fraction of L) lands in at most c of the M classes, then
E_u[R_Q²] ≥ s²·M/c.

*Proof.* Cauchy–Schwarz on the c classes. ∎

Exact word counts give (`experiments/exp023_heavy_subgroups/heavy_l2.py`):

| quotient Q | words | M | E_u[R_Q²] ≥ |
|---|---|---|---|
| centres by axis | axis-preserving | 9.5·10⁹ | 17.9 |
| coloured centres | face turns of the 3×3×3 only (mass 2.16·10⁻⁷) | 3.2·10¹⁵ | 6.3 |
| wing matchings × coloured centres | face turns only | 1.0·10²⁷ | 2.0·10¹² |
| labelled wings × corners | face turns only | 2.3·10³⁰ | 3.0·10⁻² (a bound on the excess over the constant part; corrected 2026-12-31, was 1.0·10⁻⁴) |

An L² argument needs ‖R_high‖₂ ≤ (θ−r)·√p, which is about 5·10⁻⁴ for the measured sets. So:
* **Any quotient that refines "centres by axis" or "coloured centres" is out**, unless the heavy words are first separated
  from the rest. The heavy classes do not meet the cold set, so a separation is not absurd. But it leaves a density
  that is no longer the output of the walk, and no spectral estimate applies to it. (The exact low part has norm about 1.1, so
  the bounds above 6 are carried by R_high. ESTIMATE.)
* **Wings × corners** (no centres). The excess norm from the face-turn words alone is at least 0.172, about 340 times the
  allowance. These words reach exactly 3,604,333,606,207,488,000 states of wings × corners (|3×3×3 group|/12, `experiments/exp033_symmetric_targets/src/orbit.py`).
  The first version divided by the upper bound 24·|3×3×3 group| instead. That gave a valid but 288 times weaker number. The second Claude session noticed the discrepancy.
  The excess belongs to R_high if the exact low part covers at most four bodies (ESTIMATE: such functions span fewer than 9·10⁹ dimensions, far below M/c = 6.3·10¹¹).
  So an L² argument on this quotient is excluded too, unless the face-turn words are first separated from the rest (see CLAUDE_BARRIER_007). The measured coldness is also weaker: ratio about
  0.54 ± 0.03 on a fraction 10⁻³ of the positions, 0.49 ± 0.05 on 3·10⁻⁴ (`exp022_cold_set_statistics/wkonly.py`). A
  proof would also need a rigorous spectral bound on all high-body representations of S₂₄. None is known. OPEN.

## 3. Low-body weights

A function is *k-body* if it is a sum of functions of the places of at most k pieces. E_w of a k-body function is an
exact finite computation: a word recursion on k-tuples of places.

**Cost (ESTIMATE).** For functions of k pieces of one type, symmetric in k/2 pairs and under the 48 cube symmetries,
the state count is about 24!/((24−k)!·48·(k/2)!·2^{k/2}):

| k | 4 | 6 | 8 | 10 | 12 | 14 | 16 | 20 | 24 |
|---|---|---|---|---|---|---|---|---|---|
| states | 660 | 4.2·10⁴ | 1.6·10⁶ | 3.9·10⁷ | 5.9·10⁸ | 5.5·10⁹ | 3.1·10¹⁰ | 1.5·10¹¹ | 6.6·10⁹ |

Mixed piece types multiply these numbers, because fewer symmetries are shared.

**What low degree reaches (EXPERIMENTAL EVIDENCE, Monte Carlo).** The exact two-body marginals at D = 35 show that the
word density differs from uniform mainly in a few collective "preserved adjacency" modes (EXP_022). Squares of
polynomials in them give:

| weight g = q² | bodies needed | best ratio found |
|---|---|---|
| q linear in 10 features | 4 | 0.776 |
| q quadratic in 10 features | 8 | 0.667 (held out) |
| q cubic in 4 features | 12 | 0.627 |
| q of degree 7 in one feature | 28 | 0.50 |
| needed | | **0.443** |

**Reading.** The modes have short lower tails: a position cannot preserve fewer than zero adjacencies. So the cold
side is hard to isolate with a low-degree polynomial. Degree about 8–10 (32–40 bodies) would be needed, which is no
longer low-body. **FAILED at feasible size.** Integer-aware polynomials such as (n−1)(n−2) in one adjacency count n
do better per degree, but a single count reaches only 0.72–0.80.

### Several overlapping quotients

Can a weight that adds functions of *different* quotients beat the best single class?

**Theorem 3 (acyclic families give nothing new).** Let A, B, C be independent coordinates of a uniform position (for
example corners, wings and coloured centres of the anchored cube). Let every class density of the words on A×B and on
B×C be at least θ (mean density 1, θ < 1). Then E_w[g] ≥ θ·E_u[g] for every g(a,b,c) = g₁(a,b) + g₂(b,c) ≥ 0.

*Proof.* Write the two class densities as p_AB = θ + (1−θ)q_AB and p_BC = θ + (1−θ)q_BC. Then q_AB, q_BC ≥ 0. They have the
same marginal q_B, because the words have only one marginal on B. Put q̂ = q_AB·q_BC/q_B, and q̂ = 0 where q_B = 0.
Then p̂ = θ + (1−θ)q̂ ≥ θ has the same two marginals as the words. So E_w[g] = E_u[p̂·g] ≥ θ·E_u[g]. ∎

* The proof works for every decomposable (junction-tree) family of coordinate sets. The case of a trivial B is the
  max-flow lemma of BARRIER_003.
* **Cyclic families can help.** On {±1}³ take the density 1 − (ab+bc+ca)/4. All pair classes have density ≥ 3/4, but
  g = (a+b+c)² uses only pair classes and has ratio 1/2.
* Both statements were checked in rational arithmetic (`experiments/exp024_nogo_audit/jtree.py`; 300 random cases
  for the theorem).
* **Consequence.** Adding certificates over {corners×wings, wings×centres} cannot beat the better of the two. Only
  weights that close a cycle, such as {corners×wings, wings×centres, centres×corners} or cycles of single pieces, can. The
  squares in the table above are of the second kind.

## 4. Exact class counts

A class of a coset space certifies when its density is below θ. The two-body model predicts how the minimum falls with
the index. It is **too optimistic**: on the two spaces where the exact minimum is known, the true logarithm is
smaller.

| space | index | model minimum | exact minimum |
|---|---|---|---|
| centres {x-axis \| rest} | 735,471 | 0.771 | 0.853839 |
| wings {\|y\| = 1 \| rest} | 735,471 | – | 0.865891 |
| centres by axis | 9.5·10⁹ | 0.595 | – |
| centres by axis × wings by chirality | 2.6·10¹⁶ | 0.525 | – |
| centres by axis × wings by axis | 9·10¹⁹ | 0.418 | – |
| centres by colour × wings by chirality | 8.8·10²¹ | 0.384 | – |

* Even with the optimistic model the index must be about 10¹⁹ or more. With the observed shrinkage (a factor of
  about 0.6 in the logarithm) it is larger still.
* Direct search for one position costs about |L≤17.5| ≈ 10²³ words per side (BARRIER_002).
* Relation pruning lowers ρ to 2.0509 (weight ≤ 6) and raises the threshold to 0.4876. The exact joint runs of
  EXP_025 confirm that pruning is almost uniform over classes, so the two gains nearly multiply. The minimum still
  needs an index of about 10¹⁸ or more.

**Infeasible here.** This is a resource estimate, not an impossibility theorem.

## 5. What the statistics say

See EXP_022 for the preregistered test. In short (EXPERIMENTAL EVIDENCE):

* A weight g was trained and then frozen. On 5·10⁸ words and 5·10⁸ uniform positions, E_w[g]/E_u[g] = 0.4148 ± 0.0024,
  against θ = 0.4430. That is z = −11.35. An independent program with new samples gives 0.4185 ± 0.0039, z = −6.19.
* The weight lives on a dense set: g > 0 for a fraction 3.6·10⁻⁴ of all positions.
* So a certificate in the sense of Theorem 1 almost certainly exists, and it is explicit. What is missing is a
  deterministic evaluation of E_w[g] to within about 6% (E_u[g] is needed to the same accuracy).

## 6. Other architectures considered

* **Supersolutions.** One looks for functions φ_j with φ_{j+1} ≥ Aφ_j pointwise, in a closed class such as products or
  exponentials of pair energies. The bound is rigorous without any L² norm. But each of the 35 steps loses a
  supremum over all positions. The total loss must stay below ln(0.443/0.35) ≈ 0.24, about 0.007 per step.
  No class with so small a loss is known. OPEN, no candidate.
* **Coarsening by the maximum over a fibre.** One evolves exactly for j₀ steps on a fine space and then takes maxima on
  a coarse one. The loss is small only when the fine distribution has equidistributed inside the fibres. That needs
  about 20.7^{j₀} ≥ the fine index, so the fine space must be handled in full. No saving over §4.
* **Low-rank factorisation across centres | wings.** Exact propagation multiplies the rank by up to 189 per syllable.
  Compression needs a supremum-norm error bound over the product space. Single-class targets have full-rank noise in
  the middle steps. OPEN, no evidence that it works.
* **Derandomisation.** §5 evaluates E_w[g] and E_u[g] by sampling. A proof needs a deterministic estimate with a few
  percent of relative error. General tools for this (explicit samplers, small-bias sets for block-permutation
  products) need spectral input on the same Cayley graph, which leads back to §2.

## 7. Classification

| item | status |
|---|---|
| Weighted principle (Theorems 1, 2) | THEOREM (elementary) |
| L² arguments on the full position space, any density | barred (exact form THEOREM; the density table is an ESTIMATE) |
| L² arguments on quotients that refine centre colourings | barred by heavy classes (THEOREM, exact counts), unless the heavy words are split off |
| L² arguments on wings × corners | excluded unless face-turn words are separated first: heavy excess ≥ 0.172 against an allowance of about 5·10⁻⁴ (corrected 2026-12-31); no spectral bound known for the rest |
| Sums over an acyclic family of quotients (Theorem 3) | THEOREM: no gain over the best single class |
| Low-body squares | FAILED at ≤ 28 bodies in the families tried |
| Single class counts | infeasible (index ≳ 10¹⁸–10²⁰, ESTIMATE) |
| Supersolutions, low-rank propagation | OPEN, no candidate |
| Deterministic evaluation of a known dense weight | OPEN; this would finish the proof |
