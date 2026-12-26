# CLAUDE_BARRIER_003 — Combining quotients, pruning and moments: what can and cannot reach a ratio below 1

Session of 2026-12-25, owner's priority override (60% OBTM ≥ 36, 35% BTM ≥ 31).

The owner asked two things (directive, points 1 and 2):

* whether the heuristic OBTM ratio of about 1.59 is rigorously attainable;
* how the certified ratio could be pushed strictly below 1.

This note collects the general facts that decide both questions. Labels:

* **THEOREM** means an elementary proof is given here. These proofs have not been reviewed by a
  second person.
* **ESTIMATE** means a resource or size estimate.
* **HEURISTIC** means the statement depends on the random-coset model of CLAUDE_CONJ_005.

Notation:

* `G` is the anchored labeled group.
* `H = H_C` is the group of centre-label permutations that preserve colours, so `|H| = (4!)^6/2`.
* `X = G/H` is the set of positions, with `N = |X| = 7.401·10⁴⁵`.
* A *covering family* is a multiset `F` of words of cost ≤ D, given by its evaluation map
  `f : G → ℕ`. Here `f(g)` is the number of words in `F` that evaluate to `g`.
* `n_x = Σ_{g ∈ x} f(g)` is the number of words of `F` that end at position `x`.
* A quotient is a `G`-map `p : X → Q = G/K` with `H ≤ K`. A class `c ∈ Q` is certified when
  `Σ_{x ∈ c} n_x < |c|`.

## 1. Tracking two quotients at once is one larger quotient (THEOREM)

**Lemma 1.** Let `x₁ = aH₁ ∈ G/H₁` and `x₂ = bH₂ ∈ G/H₂`. The `G`-orbit of `(x₁, x₂)` in
`G/H₁ × G/H₂` is `G`-isomorphic to `G/(aH₁a⁻¹ ∩ bH₂b⁻¹)`. Its size is

`|G : H₁ ∩ H₂^y| = |G:H₁| · |G:H₂| · |H₁ H₂^y| / |G|`, where `y = a⁻¹b`.

This equals the product of the two indices exactly when `H₁ H₂^y = G`.

*Proof.* The stabiliser of `(aH₁, bH₂)` is `aH₁a⁻¹ ∩ bH₂b⁻¹`; apply orbit–stabiliser. For
the size, use `|G : H₁ ∩ H₂^y| = |G:H₁| · |H₁ : H₁ ∩ H₂^y|` and
`|H₁ : H₁ ∩ H₂^y| = |H₁ H₂^y| / |H₂^y|`. ∎

**Consequence.**
* Following a word in two coset spaces at once is the same as following it in one coset space,
  the one of the intersection. No new certificate family arises.
* Its size is the product of the two sizes whenever the two subgroups are "independent", that
  is, `H₁H₂^y = G`. That is the usual case for colourings of different piece types.
* Relation pruning is a finite automaton on words, not a quotient. Joined with a quotient, it
  gives the dynamic program over (automaton state, class) used in EXP_011 and EXP_020.
  * With the best OBTM colouring quotient (51,482,970 classes) and relations of weight ≤ 6
    (238,927 automaton states), that is `1.23·10¹³` states per layer.
  * In double precision that is 98 TB per layer, and four layers are needed (ESTIMATE).

## 2. Two marginals never beat the better quotient when the quotients are independent (THEOREM)

Suppose we know, for two quotients `p_i : X → Q_i` (i = 1, 2), an upper bound `m_i(c)` on the
number of reached positions in each class. For counting certificates, `m_i(c)` is the minimum of
the class's word count and `|c|`. What is the most that these two lists of numbers imply?

**Lemma 2 (max-flow / min-cut).** The largest `|R|` over sets `R ⊆ X` with
`|R ∩ p_i⁻¹(c)| ≤ m_i(c)` for all classes is

`min over A ⊆ Q₁, B ⊆ Q₂ of   m₁(Q₁ ∖ A) + m₂(B) + |p₁⁻¹(A) ∖ p₂⁻¹(B)|.`

*Proof.* Build the network
source → `c₁ ∈ Q₁` (capacity `m₁(c₁)`) → `c₂ ∈ Q₂` (capacity `|p₁⁻¹(c₁) ∩ p₂⁻¹(c₂)|`) → sink
(capacity `m₂(c₂)`).
* Integral flows correspond exactly to feasible cell counts.
* Any feasible cell counts are realised by some set `R`, by choosing that many positions in each
  cell.
* So max `|R|` = max flow.

Put the source, `A` and `B` on the source side. The cut consists of:
* the edges source→`c₁` for `c₁ ∉ A`;
* the cell edges from `A` to `Q₂ ∖ B`;
* the edges `c₂`→sink for `c₂ ∈ B`.

Max-flow/min-cut gives the formula. ∎

**Corollary 3.** Suppose every cell `p₁⁻¹(c₁) ∩ p₂⁻¹(c₂)` has the same size `N/(n₁n₂)`, which
holds for coset spaces with `H₁H₂ = G`. Suppose also that no single class certifies, that is,
`m_i(c) = f_i := N/n_i` for every class. Then the maximum in Lemma 2 is `N`: the two marginals
together certify nothing.

*Proof.* Write `α = |A|` and `β = |B|`. Then

`|p₁⁻¹(A) ∖ p₂⁻¹(B)| = α(n₂ − β) N/(n₁n₂)`.

A direct computation gives

`cut − N = Σ_{c ∉ A} (m₁(c) − f₁) + Σ_{c ∈ B} (m₂(c) − (α/n₁) f₂)`.

When every `m_i(c) ≥ f_i`, this is at least `β f₂ (1 − α/n₁) ≥ 0`. ∎

For dependent quotients the marginals can say more than either one alone. But the joint quotient
of Lemma 1 bounds every cell, and the marginal bounds are sums of cell bounds. So tracking the
joint quotient is never worse than combining marginals. Multi-marginal certificates therefore
reduce to single coset spaces, which are subject to FA_008, FA_009 and §4.

## 3. Capping counts at class sizes changes nothing before the last step (THEOREM)

A position-level recursion may replace an intermediate count `count_d(c)` by
`min(count_d(c), |c|)`. This stays valid even with an automaton, capping each pair
(automaton state, class).

**Lemma 4.** Suppose `count_d(c) ≤ |c|` for every class `c` and every `d ≤ D − 1`. Then the
capped and uncapped dynamic programs agree through depth `D − 1`. They therefore give the same
certificate test at depth `D`.

*Proof.* Every syllable costs at least 1. Depth `D` uses only depths `D − 1`, `D − 2` and
`D − 3`, where the caps do not bind. ∎

**Data.**
* For OBTM, the global density at depth ≤ 34 is `0.10887886` (CLAUDE_RESULT_008).
* A cap can bind only in a class at least 9.18 times denser than average.
* Every class-density spread recorded so far is within a few tens of percent of the mean (corner
  fibers, EXP_007/011; colourings, EXP_016; centre colour, EXP_020). The maxima were not recorded
  for every quotient.
* So capping gives nothing for these quotients.

## 4. How small classes must be when there is no structural deficit (HEURISTIC)

In the random-coset model, the word count of a class of `s` positions is about
Poisson(`μ s`), with `μ` the mean number of words per position.
* OBTM: `μ = 2.0509` for relations of weight ≤ 6 (EXP_006); about 2 for the labeled ball
  (CONJ_003).
* By the Chernoff bound, the probability that a class is certified is about
  `exp(−s (μ − 1 − ln μ))`.
* Expecting one certified class among `N/s` classes requires `s (μ − 1 − ln μ) ≈ ln N = 105.6`,
  less lower-order terms.

| case | μ | `μ − 1 − ln μ` | class size `s` | number of classes `N/s` |
|---|---:|---:|---:|---:|
| OBTM 35, pruned words (weight ≤ 6) | 2.0509 | 0.3326 | ≈ 290 | ≈ 2.6·10⁴³ |
| OBTM 35, labeled ball (CONJ_003) | 2.0 | 0.3069 | ≈ 310 | ≈ 2.4·10⁴³ |
| BTM 30, best corner fiber (extrapolated, PROOF_003 §5) | 12.5 | 8.97 | ≈ 11 | ≈ 7·10⁴⁴ |

**Reading.**
* Random fluctuations certify only at near-position resolution.
* Any feasible quotient (≤ 10⁹ classes, so `s ≥ 7·10³⁶`) must therefore rely on a
  *structural* deficit. Its best class must hold a fraction ≤ `1/μ` of the mean density.
  * OBTM needs ≈ 0.49.
  * BTM needs ≈ 0.022 (= 1/44.77, the pruned mean at weight ≤ 5) relative to the global mean.
    The best corner fiber holds 0.30 of the mean (17.84/59.26), so another factor of about
    0.074 is needed on top of the corner deficit.
* Measured structural deficits (best class / mean):

  | quotient | best class / mean |
  |---|---:|
  | OBTM corners | 0.996 |
  | OBTM one centre colour | 0.933 |
  | OBTM best wing-frame colouring | 0.777 |
  | BTM corners | 0.301 |

  Relation pruning is almost uniform across classes. Its hard-class penalty is 0.1–1.5%
  (EXP_011, EXP_020).
* FA_008's crude additive model reaches the OBTM target at about 2·10¹⁹ classes. That is far
  beyond feasibility, but far below the 10⁴³ of pure fluctuation, because colour structure is
  not random.

## 5. Moment and Fourier certificates need square-root cancellation (THEOREM + ESTIMATE)

PROOF_003 shows the following, in the Poisson model:
* Bonferroni or LP certificates need about five binomial moments `S_k = Σ_x C(n_x, k)`, each to
  about 1%.
* Two or three moments never suffice.

The Fourier picture shows why the needed moments are out of reach.

**Lemma 5.** For unitary irreducible representations `ρ` of `G`, define
`f̂(ρ) = Σ_g f(g) ρ(g)`, and let `P_ρ` be the orthogonal projection onto the `H`-fixed vectors.
Then

`Σ_x n_x² = (1/N) Σ_ρ d_ρ ‖f̂(ρ) P_ρ‖²_HS.`

The trivial representation contributes `|F|²/N`. Every other term is ≥ 0. Moreover
`Σ_ρ d_ρ rank P_ρ = N`.

*Proof.*
* We have `Σ_x n_x² = Σ_{g,g'} f(g) f(g') 1_H(g⁻¹g')`.
* Fourier inversion gives `1_H(y) = (|H|/|G|) Σ_ρ d_ρ tr(ρ(y)* P_ρ)`, since `Σ_{h∈H} ρ(h) = |H| P_ρ`.
* Substitute `ρ(g⁻¹g')* = ρ(g')* ρ(g)`.
* Since `f` is real, `Σ_{g'} f(g') ρ(g')* = f̂(ρ)*`.
* Hence the sum is `(|H|/|G|) Σ_ρ d_ρ tr(f̂(ρ)* f̂(ρ) P_ρ)`, and `|G|/|H| = N`.
* The rank identity is the decomposition of the permutation representation on `X`. ∎

**What this means for a certificate.**
* A lower bound on `S₂` is free: drop the non-trivial terms. That is Cauchy–Schwarz.
* But PROOF_003 shows that a certificate also needs *upper* bounds on `S₃` and `S₅`. These are
  upper bounds on non-negative non-trivial Fourier mass.
* The crude bound `max_{ρ≠1} ‖f̂(ρ)‖²_op · Σ_ρ d_ρ rank P_ρ` must come within about 1% of the
  Poisson value. That value is about `|F|`, the variance of a Poisson count.
* This requires `‖f̂(ρ)‖_op ≲ |F|^{1/2}` for every non-trivial `ρ` with `H`-fixed vectors. That is
  a relative size of about `10⁻²³`, the square-root cancellation of a random set.

**Why this is out of reach (ESTIMATE).**
* Representations that factor through small quotients are far from this. The class densities of
  those quotients differ from the mean by 0.4% (corners) to 7% (one centre colour; EXP_007,
  EXP_020), whereas square-root cancellation would require deviations of order `10⁻²³`.
* Such representations can be handled exactly, but only by tracking their quotients.
* For every remaining representation, a per-step contraction of at most `(10⁻²³)^{1/35} ≈ 0.22`
  would have to be proved. Their squared dimensions sum to almost `|G| ≈ 7·10⁵³`, so most of
  them are far too large to be handled one by one.
* No known spectral technique gives such bounds for Cayley graphs of this size.
* Exact pair counting (`S₂` directly) needs a meet-in-the-middle over `B(17)` of about `3·10²²`
  elements (BARRIER_002 §4).

## 6. Status of the routes asked about

| route | what it would need | status |
|---|---|---|
| joint quotient × pruning, best colouring (≈ 1.59) | exact value of a 1.2·10¹³-state program; and even then > 1 | measured multiplicative (CLAUDE_RESULT_026); FAILED for certification (FA_010) |
| two-sided or multi-marginal tracking | reduces to one coset space (Lemmas 1–2, Corollary 3) | no new family |
| capped dynamic programs | caps bind only above density 1 (Lemma 4) | no gain |
| more colour classes | class sizes ~300 positions (random part), or a structural deficit ≤ 0.49 of mean | FA_008 extrapolation: about 2·10¹⁹ classes |
| moment / Fourier certificates | square-root cancellation for every non-quotient representation, or exact pair counts over ~10²² elements | infeasible (§5, PROOF_003, BARRIER_002) |
| short visible collisions (H_C elements, contexts) | gain of order 10⁻⁴ over 35 units | FAILED (FA_006, EXP_010, EXP_020) |

* None of this says that OBTM ≥ 36 or BTM ≥ 31 is false.
* It says that counting certificates built from coset spaces, word automata and moments cannot
  reach them at feasible sizes, unless a quotient with a much stronger structural deficit
  (≤ 0.49 of mean for OBTM) is found.
* Finding such a quotient is open. So is a non-counting route: an explicit far position with a
  distance certificate (FA_007).
