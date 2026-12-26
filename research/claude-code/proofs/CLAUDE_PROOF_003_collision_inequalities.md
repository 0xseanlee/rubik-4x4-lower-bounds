# CLAUDE_PROOF_003 — Coset-collision inequalities: which moment and multiplicity certificates can prove a lower bound

Status by section:

* §1–§4 are **THEOREMS** with elementary proofs given here.
* §5 consists of **COMPUTATIONALLY CERTIFIED** exact LP values. They are computed in
  rational arithmetic for stated *hypothetical* inputs. The inputs come from a heuristic
  model (CLAUDE_CONJ_005) and are not facts about the cube.
* §6 is **EXPERIMENTAL EVIDENCE** from exact computations on a toy Schreier graph
  (CLAUDE_EXP_012). It is not about the 4×4×4 positions themselves.
* §7 states the scope.

Written in round 4 (session 4, 2026-12-25). The owner asked for directions A
(coset-collision counting) and B (collision moments and multiplicity inequalities),
"with the direction of every inequality proved".

## 0. Setting and notation

* `G` is the labeled anchored group and `H` the colour stabiliser.
* `Ω = H\G` is the set of positions, with `|Ω| = N`.
* `π : G → Ω`, `g ↦ Hg`.
* Two elements give the same position iff `g g'^{-1} ∈ H`.

**Covering families.** A *covering family* for radius `D` is a finite multiset `W` of
group elements, for example the evaluations of all canonical words of weight `≤ D`, or
the labeled ball `B_G(D)` itself. It must contain at least one lift of every position
within distance `D`.

For such a family:

* `n_C = #{w ∈ W : π(w) = C}` is the multiplicity of the position `C`;
* `R = {C : n_C ≥ 1}` is the set of positions reached;
* `S_k = Σ_C binom(n_C, k)` is the k-th binomial moment, so `S_0 = N` and `S_1 = |W|`;
* `s_k = S_k/N` are the normalised moments;
* `x_n = #{C : n_C = n}/N` is the multiplicity distribution.

**What has to be certified.** OBTM ≥ D+1 follows from `|R| < N` for one covering family
of radius `D`, because then some position is not within `D`. Every certificate below is
an **upper bound on `|R|`**. A lower bound on `|R|` proves nothing about the diameter.

## 1. The support identity and the Bonferroni directions

**Theorem 1.** For every integer `r ≥ 1`, let `U_r = Σ_{k=1}^{r} (−1)^{k+1} S_k`. Then

`U_r − |R| = (−1)^{r+1} Σ_{C ∈ R} binom(n_C − 1, r)`.

So `U_r ≥ |R|` for odd `r` (an upper bound), and `U_r ≤ |R|` for even `r` (a lower
bound, useless here).

*Proof.* Take `n ≥ 1`. The partial alternating sum identity
`Σ_{k=0}^{r} (−1)^k binom(n,k) = (−1)^r binom(n−1, r)` gives

`Σ_{k=1}^{r} (−1)^{k+1} binom(n,k) = 1 − (−1)^r binom(n−1, r)`.

For `n = 0` the left side is `0 = 1[n ≥ 1]`. Summing over `C` gives the formula. The sign
of the error is `(−1)^{r+1}`, because `binom(n−1, r) ≥ 0`. ∎

**Corollary 1.1 (direction of each input).** An upper bound on `|R|` from an odd-order
truncation needs:

* an **upper** bound on every odd moment `S_1, S_3, …`;
* a **lower** bound on every even moment `S_2, S_4, …`.

A lower bound on an even moment is a certified *collision* count. An upper bound on an
odd moment `≥ 3` certifies that there are *not too many* collisions.

* Example: `U_3 = S_1 − S_2 + S_3 ≥ |R|` needs `S_2 ≥ L_2` and `S_3 ≤ U_3'`.
* Lower bounds on `S_3` or upper bounds on `S_2` have the wrong direction for this use.

**Two inequalities with the wrong direction (do not use for diameter bounds).**

* `U_2 = S_1 − S_2 ≤ |R|`.
* Cauchy–Schwarz on `R`: `(Σ n_C)² ≤ |R| Σ n_C²`, that is,
  `|R| ≥ S_1²/(S_1 + 2S_2)`.

Both are **lower** bounds on the support.

**Lemma 1.2 (monotonicity under refinement).** Suppose a partition `P` of `W` refines a
partition `P'`. For example, take cosets of `H' ≤ H` versus cosets of `H`, or cosets of `H`
versus cosets of `K ⊇ H`. Then `S_k(P) ≤ S_k(P')` for every `k ≥ 1`, with equality for
`k = 1`.

*Proof.* `binom(a+b, k) ≥ binom(a,k) + binom(b,k)` for integers `a, b ≥ 0` and `k ≥ 1`,
by Vandermonde's identity. ∎

So:

* **lower bounds on even moments** can come from *finer* partitions. The finest is labeled
  coincidences (`H' = 1`, word relations); intermediate ones use subgroups of `H`;
* **upper bounds on odd moments** can come from *coarser* partitions. One example is
  cosets of the pure-centre kernel, that is, equality of corners and wings.

At OBTM radius 35 both directions are useless in practice:

* the coarsest partition that is easy to handle, by (corners, wings) with
  `3674160 · 24! ≈ 2.3·10³⁰` classes, puts about `10¹⁶` elements of the ball in each class
  (assuming `|B_G(35)| ≈ 1.5·10⁴⁶`), so its `S_3` is astronomically larger than `N`;
* the finest computable partition (labeled relations) gives `S_2` only from word relations,
  whose density was measured in EXP_009 (CONJ_003).

## 2. Two moments: the sharp bound and why it cannot work here

**Theorem 2.** Suppose `n_C ≤ K` for every `C`. Then `|R| ≤ S_1 − 2S_2/K`.

Conversely, consider the LP relaxation: real distributions `x` on `{0, …, K}` with given
`s_1, s_2`. Every realisable pair with `s_1 ≥ 1` has some such distribution whose support
is `min(1, s_1 − 2s_2/K)`. Hence no certificate that uses only `S_1`, `S_2` and `K` can
prove more than `|R| ≤ min(N, S_1 − 2S_2/K)`.

*Proof of the bound.* For `0 ≤ n ≤ K`:

* if `n = 0`, `n − n(n−1)/K = 0 = 1[n≥1]`;
* if `n ≥ 1`, `n − n(n−1)/K − 1 = (n−1)(K−n)/K ≥ 0`.

So `1[n≥1] ≤ n − 2 binom(n,2)/K`. Now sum over `C`.

*Sharpness.* There are two cases.

1. **Case `s_1 − 2s_2/K < 1`.** Put mass on `{0, 1, K}`:
   * `x_K = 2s_2/(K(K−1))`;
   * `x_1 = s_1 − 2s_2/(K−1)`, which is `≥ 0` because `binom(n,2) ≤ (K−1)n/2` gives
     `S_2 ≤ (K−1)S_1/2`;
   * `x_0 = 1 − x_1 − x_K ≥ 0`.

   Its support is `x_1 + x_K = s_1 − 2s_2/K`.
2. **Case `s_1 − 2s_2/K ≥ 1`,** that is `2s_2 ≤ (s_1 − 1)K`. Over distributions on
   `{1, …, K}` with mean `s_1`, the factorial moment `E[n(n−1)]` takes every value
   between:
   * its minimum, attained on `{⌊s_1⌋, ⌈s_1⌉}`;
   * its maximum `(s_1 − 1)K`, attained on `{1, K}`.

   Mixtures interpolate between these. The minimum over distributions on `{1, …, K}` is
   also the minimum over all distributions on `{0, …, K}` with mean `s_1 ≥ 1`. So the
   realisable value `2s_2` is attained with `x_0 = 0`, that is, with support 1. ∎

**Corollary 2.1 (labeled ball, OBTM 35).** For `W = B_G(35)` the only a priori cap is
`K = |H| = 95,551,488`, because a coset contains exactly `|H|` elements. A two-moment
certificate proves `|R| < N` iff `S_2 > K(S_1 − N)/2`.

Under CONJ_003 (`S_1 ≈ 2N`) this needs `S_2 ≳ 4.8·10⁷·N`. Every model considered here
has `S_2 = O(N)`: in the Poisson model `S_2 = 2N`. In the exact toy of §6,
`S_2/S_1 ≤ (24 − 1)/2`, and it is 8.5 at the radius where coverage saturates. So
two-moment certificates fail for OBTM 35.

The failure is *conditional*: it needs `S_1 > N` (CONJ_003) and `S_2 ≪ KN`. There is no
unconditional proof, because nobody can bound `S_2` from above at this radius.

For canonical words (`S_1 = 2.25711425·N`, exact) the cap is even weaker, and the
conclusion is the same.

## 3. The general moment problem

**Theorem 3 (LP characterisation).** Fix `r` and a cap `K`. Given exact values
`s_1, …, s_r`, let

`P = { x ∈ ℝ^{K+1}, x ≥ 0 : Σ_n x_n = 1, Σ_n x_n binom(n,k) = s_k for k = 1..r }`

and `V_r(K) = max_{x ∈ P} (1 − x_0)`. Then:

1. **Soundness.** `|R|/N ≤ V_r(K)` for every family whose multiplicities are at most `K`
   and whose moments are `s_1..s_r`.
2. **Optimality.** No argument whose only information about the family is
   `(s_1, …, s_r, K)` can prove a smaller bound, because every point of `P` is consistent
   with that information. Up to rounding, `P` is the closure of the realisable normalised
   distributions as `N → ∞`.
3. **Duality.** `V_r(K) = min { Σ_{k=0}^{r} c_k s_k : Σ_k c_k binom(n,k) ≥ 1[n≥1] for
   n = 0..K }`. Every valid "Bonferroni-type" inequality is a dual feasible solution,
   including Theorems 1 and 2.
4. **Monotonicity.** `V_r(K)` is non-increasing in `r` (more constraints) and
   non-decreasing in `K` (more variables).
5. **Inexact moments.** If only intervals `s_k ∈ [a_k, b_k]` are certified, replace the
   equalities by these intervals. The optimum can only grow. This is the setting of any
   real certificate, where `S_2, S_4, …` come from certified collision counts and
   `S_3, S_5, …` from certified upper bounds.

*Proof.* (1) holds because the true normalised distribution lies in `P`. (2) is the
definition. (3) is LP duality: `P` is non-empty and bounded, so strong duality holds.
(4) and (5) are immediate. ∎

This is Prékopa's discrete moment problem (literature, not re-verified here):

* A. Prékopa, *Boole–Bonferroni inequalities and linear programming*, Oper. Res. 36
  (1988);
* E. Boros and A. Prékopa, Math. Oper. Res. 14 (1989).

Kwerel (JASA 70, 1975) gave the two-moment case.

## 4. Element-wise accounting and the span of a collision

**Lemma 4.1 (partner certificates).** `|R| = Σ_{w ∈ W} 1/n_{π(w)}`. Suppose that for each
`w` a number `k(w) ≤ n_{π(w)}` is certified. For example, `k(w) = 1 +` the number of
*exhibited* elements of `W` in the same coset as `w`. Then `|R| ≤ Σ_w 1/k(w)`.

*Proof.* Each `C ∈ R` contributes `n_C · (1/n_C) = 1` to the identity, and
`1/k(w) ≥ 1/n_{π(w)}`. ∎

**Lemma 4.2 (where a collision lives).** Let `y = p·u·q` and `z = p·v·q` be words with a
common prefix `p` and a common suffix `q`. Then `π(ev y) = π(ev z)` iff

`ev(u)·ev(v)^{-1} ∈ ev(p)^{-1} H ev(p)`.

The suffix is irrelevant. The prefix acts only by conjugation, so it determines the
colour context in which `u` and `v` are compared. With an empty prefix the context is
the solved colouring: this is the prefix rule of CLAUDE_PROOF_001.

*Proof.* `ev(y)ev(z)^{-1} = ev(p) ev(u) ev(v)^{-1} ev(p)^{-1}`, and this lies in `H` iff
`ev(u)ev(v)^{-1}` lies in the conjugate `ev(p)^{-1} H ev(p)`. ∎

*Span.* The span of a colliding pair is the total weight `|u| + |v|` of the differing
middles, with `p` and `q` chosen maximal. A **structured family** of collisions is a rule
that produces colliding pairs from short data:

* local relations in a context, where the span is small (EXP_010 measured all of them up
  to weight 6 for OBTM and weight 5 for BTM);
* prefix relations;
* conjugates `a·h·a^{-1}` of short `h ∈ H`.

**Consequence for directions A and B (rigorous part).** By Lemma 1.2 and Lemma 4.1, a
structured family gives:

* certified **lower** bounds on `S_2` and on the partner counts `k(w)`;
* nothing on the odd moments.

Lemma 4.1 needs no odd moments. But it needs *many* certified partners (§5.2).

## 5. Exact LP values for the inputs the problem would need (COMPUTATIONALLY CERTIFIED for hypothetical inputs)

Code: `experiments/exp013_moment_bounds/moment_lp.py` and `partner_requirement.py`.
These use an exact rational two-phase simplex with Bland's rule. The inputs are the
moments of a Poisson(μ) multiplicity distribution, `s_k = μ^k/k!`. That is the
random-coset model of CONJ_005. **The input is heuristic; the LP value for that input is
exact.**

### 5.1 How many moments a certificate needs

The LP optimum `V_r(K)` is the best possible bound on `|R|/N` from `S_1..S_r`.

| μ (case) | r ≤ 3 | r = 4 | r = 5 | r = 7 | r = 9 | truth `1 − e^{−μ}` |
|---|---|---|---|---|---|---|
| 2.0 (labeled ball OBTM 35, CONJ_003) | 1 exactly | `1 − 2/(3K)` for K = 20, 40, 80, 160 (29/30 … 239/240) | 8/9 exactly (K = 20, 40, 80) | 0.8667 | 0.86476 | 0.86466 |
| 2.050926 (pruned words, exact count) | 1 | 0.99876 (K = 40); 1 (K = 160) | 0.896004 | 0.87354 | 0.87150 | 0.87138 |
| 2.25711425 (canonical words, exact count) | 1 | 1 (K = 40, 160) | 0.921955 | 0.89830 | 0.89554 | 0.89535 |
| 12.5 (BTM 30 best fiber, extrapolated) | 1 | 1 | 1 | 1 | 1 (K = 40, 80) | 0.999996 |

Reading the table:

* **Two or three exact moments never suffice** in the regimes that matter. Four suffice
  only on the measure-zero boundary μ = 2, and there only with a margin `O(1/K)`. That
  margin is useless for `K = |H|`.
* **Five exact moments would suffice for OBTM 35** in the model, with a margin of 8–11%.
* **For BTM** the support deficit is below 10⁻⁵. Even nine moments give nothing.

**Accuracy needed** (Bonferroni form, column "tolerance" of `moment_lp.py`). For
`U_5 < N`, each of `S_1, …, S_5` must be known to a relative accuracy of about 1%
(1.06·10⁻² at μ = 2; 7.4·10⁻³ for pruned words). For canonical words `U_5 > N`, so
order 7 is needed, at about 1%.

`S_5` counts 5-element subsets of `B_G(35)` inside one coset. In the model these are
generic coincidences of length about 70 (§4). No method is known even to *estimate*
them rigorously.

### 5.2 Partner certificates (Lemma 4.1)

Suppose a certification method can establish at most `k − 1` partners per element. The
best bound is then `|W|·E[1/min(M, k)]`, where `M = 1 + Poisson(μ)` is the size-biased
multiplicity.

| case | k = 1 | 2 | 3 | 4 | 5 | 8 | ∞ |
|---|---|---|---|---|---|---|---|
| OBTM 35, labeled ball (μ = 2) | 2.000 | 1.135 | **0.937** | 0.883 | 0.869 | 0.865 | 0.865 |
| OBTM 35, canonical words (μ = 2.257) | 2.257 | 1.247 | **0.999** | 0.925 | 0.903 | 0.895 | 0.895 |
| BTM 30 best fiber (μ = 12.5) | 12.5 | 6.25 | 4.17 | 3.13 | 2.50 | 1.58 | 1.000 |

So a collision certificate for OBTM 36 would have to *exhibit two partners* for most
elements of a ball of `≈ 1.5·10⁴⁶` elements. One partner each is not enough. The
partners are generic long coincidences (Lemma 4.2 and §4), not structured ones.

## 6. What an exact toy says about these assumptions (EXPERIMENTAL EVIDENCE, CLAUDE_EXP_012)

**Toy.** The labeled level is X = (permutation of the 7 non-anchor corners) × (ordered
slots of the 4 centre stickers of one colour), with 1,285,320,960 states. The coloured
level is Y, the same with the 4 stickers unordered, with 53,555,040 states. Both are
Schreier graphs of the anchored 4×4×4 group with OBTM costs. Every multiplicity
`m_y(D) ∈ [0, 24]` is computed exactly.

1. **Strong over-dispersion.** `Var(m)/E(m)` is 1.54, 1.89 and 2.27 at D = 5, 6, 7. The
   Poisson model has 1, and binomial(24, q) has `1 − q ≤ 1`.
2. **More uncovered states than the independent-lift model predicts.** At D = 7
   (μ = 3.36):
   * 14.6% of Y is uncovered;
   * the independent-lift model, applied fiber by fiber over the corner states, predicts
     6.2%;
   * Poisson predicts 3.5%.

   At D = 8 (μ = 17.2):
   * 448 states are uncovered;
   * Poisson predicts 1.8;
   * every one of the 448 has 23 or 24 lifts at distance 9.
3. **The LP on exact toy moments behaves as in §5.**
   * D = 7: `V_r(24)` = 1 for `r ≤ 4`, then 0.946 (r = 5), 0.880 (7), 0.863 (9) and
     0.855 (12), against a truth of 0.8543.
   * D = 8: the true cap 24 is needed, and the first `r` with `V_r < 1` is **17**. With the
     cap relaxed to 60, `V_8 = 1`.

4. **BTM version of the same toy.**
   * Over-dispersion reaches `Var/Mean = 7.0` at D = 6, where μ = 2.26 and only 49% of
     Y is covered. Poisson would predict 90%.
   * At D = 7 (μ = 13.7, close to the BTM best-fiber estimate) 1.58% of Y is uncovered.
     Poisson predicts 1.1·10⁻⁶, and the per-fiber independent model 0.43%.
   * `V_r(24) < 1` first at r = 3 (D = 6) and r = 10 (D = 7). With cap 60, no r ≤ 8
     works at D = 7.

**Interpretation (heuristic).** Lift distances are positively associated. One reason is
`|d(hg) − d(g)| ≤ d(h)`; another is shared non-centre state. Positive association makes
`m_y` over-dispersed and raises the uncovered fraction above the independent prediction.
If the same happens for the 4×4×4, then:

* CONJ_005's figures (13% beyond OBTM 35; 10⁻⁶ to 10⁻⁸ of the best BTM fiber beyond 30)
  would be *underestimates* of the far positions;
* the moment certificates would still need many exact moments of generic coincidences:
  order ≥ 5 for OBTM in the model, and about 10–17 with a tight cap in the toys. A tight
  cap is not available for the cube.

The toy has fibers of size 24, not `|H| ≈ 10⁸`, and a diameter of 10. The transfer is
unproven.

## 7. Scope: a limitation of these certificates, not of all proofs

What is proved here (Theorems 1–3, Lemmas 1.2, 4.1 and 4.2) is a statement about the
**class of moment certificates**: proofs whose only input about the covering family is
numerical information on its multiplicity distribution.

* Within that class, the exact LP gives the best possible bound for any input.
* Under the model inputs, OBTM 36 needs essentially exact knowledge of five binomial
  moments of generic long coincidences.

Nothing here rules out proofs that use other structure, for example:

* an explicit position together with a certificate of its distance (CLAUDE_FA_007);
* an algebraic invariant;
* a description of `H ∩ B_G(70)`;
* a covering family whose collisions are forced by a mechanism that the moments do not
  see.

The figures in §5 are exact for their inputs. Their relevance to the cube rests on
CONJ_003 and CONJ_005, which remain conjectures.
