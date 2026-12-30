# CLAUDE_PROOF_006 — Exact tools for the high-order part of the word law (OBTM, D = 35)

Session of 2026-12-28/30 (Discord seminar round 2; owner's directive "rigorous upper bounds for the multiplicative cumulants and the high-order remainder").
Ordinary six-colour cube, DBL corner fixed. **No result here is a new bound; OBTM ≥ 36 stays OPEN.** Not reviewed by a peer, not in Lean.
Programs and outputs: `experiments/exp032_remainder_control/`.

**In short.**
1. *Uniform sign rule* (Theorem 1): in **every** unitary representation, of every body order, the averaged word operator satisfies T₃₅ ≥ −2.4·10⁻¹⁵.
   So positive-definite high-order terms have a known sign, without any spectral estimate or coset graph.
2. *Decoupling identity* (Theorem 2): the error of "product of clusters" is an explicit sum over the one letter that both clusters share.
3. *Averaged bound for multiplicative cumulants* (Theorem 3): the sum of all higher cumulants, averaged over a target law, is at most the logarithm of one
   expectation; no factor |Q|.
4. *Maximal correlation* (Theorem 4): the step between two clusters needs an operator norm, not a collision number. It has no hot peak. Measured: ≈ 0.02.
5. *All-cut reduction* (Proposition 6): on contact-free positions r = P(all 108 contacts cut)·r(· | all cut), and the second factor is close to 1 on cold sets (sampled 1.03–1.05).

## 0. Setting

* Letters: the nine cuts c_{a,κ} (axis a ∈ {x,y,z}, layers κ..3 turned together by 90°). The three cuts of one axis commute; each has order 4.
  A syllable on axis a is a product of 1, 2 or 3 non-trivial powers of the cuts of a; its cost is the number of cuts used (OBTM).
  Words are canonical: consecutive syllables have different axes. L_D = set of words of cost ≤ D, |L₃₅| = 1.6705·10⁴⁶, N = 7.4012·10⁴⁵ positions.
* For a finite set Q of placements (transitive action) let u be the uniform law, o the start, and r(q) = |Q|·P_w(W·o = q) for a uniform word w ∈ L₃₅.
  E_u[r] = 1. If r(q) < θ = N/|L₃₅| = 0.44304 **on average over a set of positions of the coloured puzzle** then OBTM ≥ 36 (θ = 0.48843 for the pruned language).
* For a unitary representation ρ let T̃_D = Σ_{W ∈ L_D} ρ(W) and T_D = T̃_D/|L_D|. L_D is closed under inversion, so T_D is self-adjoint.

## 1. The uniform sign rule

**Theorem 1 (THEOREM; computer-assisted constant).** Let R = 7/50. For every finite-dimensional unitary representation ρ,

  T_D ≥ −ε_D·1, ε_D = C_D·R^{−D}/|L_D|, with C₃₅ < 52 and ε₃₅ < 2.4·10⁻¹⁵ (ε₁₇ < 4.7·10⁻⁷, ε₁₈ < 1.7·10⁻⁷).

*Proof.* Let P_{a,κ} be the projection onto the vectors fixed by c_{a,κ}. Then ρ(c+c²+c³) = 4P−1, the syllables of axis a sum to
S_a(z) = Π_κ(1+z(4P_{a,κ}−1)) − 1, and the alternating words to W(z) = Σ_W z^{cost(W)}ρ(W) = M(z)⁻¹ with

  M(z) = Q_x(z)+Q_y(z)+Q_z(z) − 2, Q_a(z) = Π_κ(1+z(4P_{a,κ}−1))⁻¹.

(With W_a the words that begin on axis a: W_a = S_a(W−W_a), so W_a = (1−Q_a)W and W = 1+ΣW_a.) The projections of one axis commute, so Q_a(z) is diagonal
with eigenvalues q_j(z) = (1+3z)^{−j}(1−z)^{−(3−j)}, j = number of cuts of a that fix the vector. For a unit vector v the number ⟨v,M(z)v⟩ is therefore
3h − 2 with h in the convex hull H(z) of q₀(z),…,q₃(z).

(i) *Separation.* Put τ(x) = 0.078 + 0.54x > 0. For |z| ≤ R, z = x+iy, y ≥ 0 and all j: Re q_j(z) − τ(x)·Im q_j(z)/y > 2/3 (at y = 0 read the derivative). Multiplied by
|1+3z|^{2j}|1−z|^{2(3−j)} this is a polynomial inequality in x and y²; it was checked with exact rational arithmetic on 1051 boxes (`sign_cert.py`).
Consequences: 2/3 ∉ H(z) off the real axis, so |⟨v,M(z)v⟩| ≥ κ(z) := 3·dist(2/3, H(z)) > 0 for unit vectors v; M(z) is invertible there with ‖M(z)⁻¹‖ ≤ 1/κ(z).
At a real zero x of ⟨v,Mv⟩ the inequality gives Σ w_j q_j′(x) < 0, so ⟨v,M′(x)v⟩ < 0. No zero lies in (−R, z₀), z₀ = (1.5^{1/3}−1)/3 = 0.04824, because there every q_j > 2/3.

(ii) *Poles.* By (i) the poles of W in |z| < R are real, lie in [z₀,R), are simple, and have residues −B_i with B_i ≥ 0 (Rellich: the analytic eigenvalues of M(x) cross zero with negative slope).

(iii) *Contour.* T̃_D = (2πi)⁻¹∮_{|z|=r<z₀} W(z)K(z)dz with K(z) = z^{−D−1}/(1−z) − R^{−D−1}/(1−R); the constant may be subtracted because W is analytic inside.
Moving the circle to radius R gives T̃_D = Σ_i K(x_i)B_i + (2πi)⁻¹∮_{|z|=R}WK dz. K decreases on (0,R] and K(R) = 0, so K ≥ 0 on [z₀,R] and the sum is ≥ 0. The integral is at most
R^{−D}/(1−R)·π⁻¹∫₀^π(2|sin((D+1)φ/2)|+Rφ/(1−R))/κ(Re^{iφ})dφ. It is finite: near φ = 0 both numerator and κ vanish linearly; near φ = π, κ ≥ 3(q₀(−R)−2/3) = 0.0249 > 0.
Its value C_D R^{−D} is bounded by an upper sum over 2·10⁶ cells with Lipschitz constants (`sign_cert.py`, step 2; double precision, relative cell error ≤ 0.11 %). (If a pole lies on |z| = R, use R′ ↑ R.) ∎

*Correction (2026-12-30).* The first version (commit d241a93) used κ = 3my/√(y²+τ²). That bound vanishes at z = −R, where the integral then diverges logarithmically; the floating-point quadrature had hidden this.
The value given there, 2.1·10⁻¹⁴, is still a correct bound, because the present one is smaller.

* Only the relations "three commuting cuts of order 4 per axis" are used. The bound holds for all placements, colourings and body orders at once.
* Check: smallest eigenvalues of T_D on 1–2 piece spaces for D = 1..17 lie above −ε_D and shrink by ≈ 1/3 per unit of cost, as the first negative singularity
  z = 1−1.5^{1/3} = −0.1447 predicts; the representation "every cut = −1" has the value −1.66·10⁻¹⁷ at D = 35 (`sign_smallD.py`). So ε_D is too large by a factor of about 20–150.

**Corollary 1.** For every positive-definite function P on the group, E_w[P(W)] ≥ −ε₃₅P(e). In particular E_w[χ(W)] ≥ −ε₃₅χ(1) for every character χ.
If a weight h ≥ 0 has a part h_hi for which −h_hi is positive definite about the start, then E_w[h] ≤ E_w[h − h_hi] + ε₃₅|h_hi(o)|.

**Corollary 2.** T̃_D = Σ_i K_D(x_i)B_i + E_D for all D at once: the points x_i ∈ [z₀,R) and the operators B_i ≥ 0 do not depend on D, and ‖E_D‖ ≤ C_D R^{−D}.
So every mode with a rate above 1/(Rλ₀) = 0.345 per unit of cost has a real positive growth rate and enters with a positive sign.

**Corollary 3 (one depth, no split).** For an invariant subspace V of L²(Q) with projection Π and a weight h,
|E_w[Πh]| ≤ √((r^V(o→o)+ε₃₅ d_V)·(⟨Πh,TΠh⟩+ε₃₅‖Πh‖²)) + ε₃₅|(Πh)(o)|, where r^V(o→o) is the part of the return density in V at the **same** depth 35 and d_V ≤ |Q|.
(Cauchy–Schwarz for the form T+ε₃₅ ≥ 0.) Useful only while ε₃₅|Q| is small, i.e. |Q| ≲ 10¹⁴.

*Limits (EXPERIMENTAL EVIDENCE).* With exact one-piece marginals the sign rule did not improve the best certificate on six two-piece clusters (`sign_lp.py`). In a toy contact gas (36 contacts) it
lowers the best order-4 certificate from 0.4577 to 0.4370 (`toy_sign.py`). It is free, but it is not enough alone.

## 2. The decoupling identity

Let A₁,…,A_m be disjoint sets of pieces, h_j ≥ 0 a function of the placement x_j of A_j, and G_j(x_j; a, c) = E[h_j(W·x_j)] over the words W of cost ≤ c whose first axis is not a.
These are single-cluster functions, computable by an exact DP on A_j alone.

**Theorem 2 (THEOREM).** E_w[Π_j h_j] − Π_j E_w[h_j] = Σ over the prefixes V of a random word (the empty prefix included) of E[ E_s Π_j G_j(s·x_j; ·) − Π_j E_s G_j(s·x_j; ·) ],

where s is the next syllable (or "stop") drawn from its exact conditional law given the last axis and the remaining budget.
*Proof.* Π_jG_j evaluated along the prefix goes from Π_jE_w[h_j] to Π_jh_j(end). G_j is a martingale for the exact law of s, Π_jE_sG_j = Π_jG_j(x_j); telescope. ∎

For two clusters each bracket is the covariance, over the **single common letter** s, of G₁(s·x₁) and G₂(s·x₂). Checked in double precision on wings 0, 1 and one corner:
E_w[h₁h₂h₃] − product = −6.806853·10⁻⁵, identity error 1.8·10⁻¹⁵; contributions fall by ≈ 0.74 per unit of remaining cost (`ident.py`).

## 3. An averaged bound for the multiplicative cumulants

Write ln r = Σ_S κ_S, and for a partition into clusters ln r = Σ_j ln r_{A_j} + (all κ_S with S in no single cluster).

**Theorem 3 (THEOREM).** For every probability ν on Q with r > 0 on its support,

  min_q ln r(q) ≤ E_ν[ln r] ≤ Σ_j E_ν[ln r_{A_j}] + ln E_w[ (dν/du) / Π_j r_{A_j} ].

*Proof.* E_ν[ln(r/Πr_{A_j})] ≤ ln E_ν[r/Πr_{A_j}] (Jensen), and E_ν[r·g] = E_w[(dν/du)·g]. ∎

So the ν-average of **all** cluster-crossing cumulants of all orders is at most one logarithm of an expectation. If ν is a product of cluster laws, Theorem 2 applies to that expectation.
Check on the 11,592 states of wings 0, 1 and one corner (`star_check.py`): for {w0,w1} | {K} the true correction is −1.6·10⁻⁵ and the bound +3·10⁻⁸; for {w0} | {w1} | {K} it is
−1.07·10⁻³ and −1.9·10⁻⁴ (tilt exponent 32).

**Proposition 5 (tilt identity).** For H on Q: ln E_w e^{tH} − ln E_u e^{tH} = t(E_w−E_u)[H] + ∫₀ᵗ (t−s)(Var_{w,s}H − Var_{u,s}H) ds, Var_{·,s} = variance under the law tilted by e^{sH}. (Taylor with remainder.)

## 4. Two clusters: the operator norm replaces the collision number

For A and B with different piece types (so Q = Q_A × Q_B) let ρ(A,B) = sup Corr_w(φ(x_A), ψ(x_B)) be the maximal correlation under the word law: the largest singular value of the matrix
K = (r_{AB} − r_A r_B)/√(r_A r_B)/√(|Q_A||Q_B|).

**Theorem 4 (THEOREM, standard).** |E_w[h_A h_B] − E_w[h_A]E_w[h_B]| ≤ ρ(A,B)·sd_w(h_A)·sd_w(h_B).

The L² route of BARRIER_007 bounds K by its Hilbert–Schmidt norm, i.e. by a collision number; that is where the hot peak and |Q| enter. The operator norm has neither.
Exact values from five-piece densities (COMPUTATIONALLY CERTIFIED in double precision, `cross.py`; labelled centre slots serve only as a diagnostic, never in a certificate):

| A | B | touching at the start | Hilbert–Schmidt | ρ(A,B) |
|---|---|---|---|---|
| wings 12,18,8 | corner 3 | yes | 0.0659 | 0.01953 |
| wings 6,8,4,2 | corner 1 | yes | 0.0661 | 0.01955 |
| wings 2,5,3 | corners 0,2 | yes | 0.0671 | 0.01623 |
| wings 0,2,1,4 | centre slot 0 | yes | 0.0695 | 0.02083 |
| wings 0,1,2 | centre slots 0,6 | yes | 0.0841 | 0.02224 |

ρ does not grow visibly with the number of pieces. For the tilts h = r^{−β} the true relative error of the product is ≤ 4.3·10⁻⁵ (wings | corners) and ≤ 2.8·10⁻³ (wings | centre slots) up to β = 128.
A proof that ρ(A,B) ≤ 0.05 for larger clusters is OPEN. What such a bound could and could not give is in FA_016.

## 5. All-cut reduction

A **contact** is one of the 108 pairs of neighbouring pieces of the solved cube (24 corner–wing, 12 wing–wing, 24 centre–centre, 48 wing–centre). A word *cuts* a contact if some letter turns exactly one of the two pieces.
A position is **contact-free** if no two neighbouring slots hold pieces whose common faces all show equal colours. (This uses colours only, not labelled stickers.)

**Proposition 6 (THEOREM).** If the position q is contact-free, every word reaching q cuts all 108 contacts, so r(q) = P_w(all cut)·r(q | all cut).
*Proof.* A pair that is never cut moves as one rigid block. At the end it still consists of two neighbours with equal colours on every common face. ∎

Sampled values (EXPERIMENTAL EVIDENCE):
* P_w(all cut) = 0.43069 ± 0.00015 for all words, already below θ = 0.44304. For words that are also pruned: 0.90707·0.43499 = 0.3946, that is 0.8906 words per position. (10⁷ words, `prL.cpp`.)
* So OBTM ≥ 36 follows if the pruned all-cut words have relative density < 1.1229 on some set of contact-free positions.
* Measured densities (1.0·10⁴ contact-free word ends, 1.6·10⁴ contact-free reference positions, `cfmitm.cpp`; L = pair potential of EXP_022):

| set | share of all positions | density of the pruned all-cut words | pruned words per position |
|---|---|---|---|
| all contact-free positions | 1.61·10⁻⁶ | 1.214 ± 0.019 | 1.081 ± 0.017 |
| contact-free, L ≤ −1.00 | 8.3·10⁻⁷ | 1.095 ± 0.024 | 0.975 ± 0.022 |
| contact-free, L ≤ −1.10 | 4.7·10⁻⁷ | 1.046 ± 0.032 | 0.931 ± 0.028 |
| contact-free, L ≤ −1.15 | 3.2·10⁻⁷ | 1.029 ± 0.039 | 0.916 ± 0.034 |

**Reading.** On cold contact-free sets the words that cut everything are almost equidistributed, so nearly the whole deficit comes from the factor P_w(all cut). The slack left for a proof is only about 7 %.
A bound on P_w(all cut) alone must therefore be sharp: with density 1.046 one needs P_w(pruned, all cut) < 0.424. The linear programme from the sums S₁..S₄ of never-cut probabilities (≈ 1.1·10⁵ classes of glued pairs with 24⁴
states each) gives only 0.5165 for all words (sampled S_i; degree 5: 0.5083). **That route is not sufficient** (correction of the proposal in the seminar post 3/10).

## 6. What is still missing

A bound for the remaining equidistribution statement: any one of (a) the half-depth collision number with a positive model (BARRIER_007 §3), (b) ρ(A,B) or a finer inequality for large clusters, (c) operator norms of T on all representations
with many bodies. Each is a statement about > 10¹² states or infinitely many representations. None is proved.
