# CLAUDE_BARRIER_007 — What a split bound for the high orders needs, and why "exact up to four bodies plus a norm bound" fails

Session of 2026-12-28/30. Corrects the tail bound proposed in GEMINI_CHECKPOINT_023/024 and gives the version that is true.
OBTM ≥ 36 stays OPEN. Notation of PROOF_006. Programs: `experiments/exp032_remainder_control/` (`chkB.py`, `split.cpp`, `fixpt.cpp`).

Credit. The error, the exact norms and the block modes in §1 and §4 were first written down by the parallel session B (Drive, `CLAUDE_CP024_AUDIT_B_20261229`).
Gemini withdrew the plan independently in CP024. Both sets of numbers were recomputed here with own code (`chkB.py`), except B's point 4 (split at the cold state). New here: §2, §3, §5, §6.

## 1. The flaw

Plan of CP023/CP024: r(q) = (exact part of ≤ 4 bodies) + R(q), and R(q) small because T is small on the space V_{≥5} of the higher orders.

For a point target the correct inequality is |R(q)| ≤ |Q|·‖T₃₅|_{V≥5}‖ (THEOREM). The factor |Q| cannot be dropped: δ_o and δ_q have norm √|Q| relative to u.
With ‖T₃₅|_V‖ = ρ³⁵ the requirement |R| ≤ 0.03 reads

| pieces | \|Q\| | rate ρ needed |
|---|---|---|
| 11W+7K | 3.66·10²⁰ | 0.2339 |
| 12W+7K | 4.76·10²¹ | 0.2173 |
| 24W | 6.20·10²³ | 0.1891 |
| 24W+7K | 2.28·10³⁰ | 0.1228 |

The exact five-body norms have rates 0.6950 and 0.6795. Even an ideal walk has 1/√λ₀ = 0.2196. For 12W+7K the bound is |Q|·2.94·10⁻⁶ = 1.4·10¹⁶, too large by a factor of about 5·10¹⁷. That says nothing about the size of R(q) itself.

## 2. The corrected inequality

Let n₀ < 35. Cut every canonical word of cost ≥ n₀ at its first syllable boundary with cost ≥ n₀: W = W₂W₁, W₁ applied first. There are nine strata i = (last axis of W₁, cost of W₁ ∈ {n₀,n₀+1,n₀+2});
W₂ runs over all words of cost ≤ 35−cost(W₁) that do not begin on that axis. Let p_i be the share of stratum i, f_i the density of W₁·o, and g_i[h](x) = E[h(W₂·x)].

**Theorem 1 (THEOREM).** For every h on Q and every invariant subspace V with projection Π, up to the share |L_{n₀−1}|/|L₃₅| < 10⁻²³ (n₀ = 17) of shorter words times max|Πh|,

  |E_w[Πh]| ≤ Σ_i p_i ‖Πf_i‖₂·‖Πg_i[h]‖₂ ≤ Σ_i p_i ‖Πf_i‖₂·‖S_i|_V‖·‖Πh‖₂  (norms with respect to u; S_i = averaged operator of W₂ in stratum i),

and for arbitrary positive functions m_i (weights):  |E_w[Πh]| ≤ Σ_i p_i ‖Πf_i/√m_i‖₂·‖√m_i·Πg_i[h]‖₂.

*Proof.* The factorisation is unique and the two parts are independent within a stratum, so E_w[Πh] = Σp_i⟨f_i,Πg_i[h]⟩ = Σp_i⟨Πf_i,Πg_i[h]⟩. Cauchy–Schwarz, with or without the weight. ∎

What changes against CP024: there is no straddle term, and the target costs ‖h‖₂, not √|Q|. A target with density δ in Q has ‖h‖₂ = δ^{−1/2}; the weights that are cold enough in sampling have ‖h‖₂ ≈ 30–250.
The noise floor ‖h‖₂·√(|Q|/(N₁₇N₁₈)) (heuristic: random endpoints) is then only 3·10⁻⁷ to 3·10⁻⁶ even for all 24 wings and 7 corners. A point target cannot profit (‖h‖₂ = √|Q|).

**Rates now needed** for a remainder ≤ 0.03 (arithmetic from Theorem 1; ‖Πf₁₇‖ is an assumption, it is the uncertified half-depth collision number):

| first half | ‖Πf‖₂ | ‖h‖₂ | rate needed on V |
|---|---|---|---|
| cost 17, assumed | 1 | 30 | 0.681 |
| cost 17, assumed | 5 | 30 | 0.623 |
| cost 17, assumed | 5 | 250 | 0.554 |
| cost 8, exact enumeration¹, 12W+7K | 3.3·10⁵ | 30 | 0.483 |
| cost 8, exact enumeration¹, 24W+7K | 7.1·10⁹ | 30 | 0.334 |

¹ ‖f₈‖₂ = √(|Q|/N₈) if the N₈ ≈ 4.5·10¹⁰ words have distinct endpoints; repetitions make it larger.

## 3. Exact small-model test

Clusters outside the quotients already verified by Gemini. All values are exact in double precision (split sum − direct value ≤ 3·10⁻¹⁴). "Remainder" is the part of E_w[h] beyond functions of k pieces, n₀ = 17.
L¹ = Σp_iE_u|Πf_i·Πg_i|; "model" = weighted bound with m_i = f_i; "plain" = unweighted bound.

| pieces | k | weight h | ‖h‖₂ | true remainder | L¹ | model | plain |
|---|---|---|---|---|---|---|---|
| w0,w6,w7,k1,k2 | 2 | coldest state | 2143 | +0.01209 | 0.0437 | 0.0873 | 0.2595 |
| | 2 | coldest 10⁻³ | 31.6 | +0.01055 | 0.0207 | 0.0292 | 0.0718 |
| | 2 | coldest 10⁻¹ | 3.2 | +0.00255 | 0.0033 | 0.0049 | 0.0062 |
| | 3 | coldest state | 2143 | +0.00338 | 0.0099 | 0.0239 | 0.0896 |
| | 3 | coldest 10⁻³ | 31.6 | +0.00217 | 0.0037 | 0.0058 | 0.0189 |
| | 3 | tilt r⁻⁸ | 1.1 | +0.00011 | 0.00012 | 0.00017 | 0.00021 |
| w0,w1,w8,w16 | 2 | coldest 10⁻³ | 31.6 | +0.00086 | 0.0012 | 0.0020 | 0.0044 |
| w0,w6,w7,k1 | 1 | coldest 10⁻³ | 31.6 | −0.0731 | 0.1036 | 0.1327 | 0.2660 |

* Dense weights beat the point target: the plain bound falls by a factor 3.6–4.7 at density 10⁻³ (k = 2, 3), while the remainder itself falls by less than 1.6.
* The positive weight m removes the hot peak: a further factor 2.5–3.3 at density 10⁻³. The model bound is then 2.7 times the true remainder.
* *Variant without a collision number (FAILED).* Since f_i is a probability density, E_w[Πh] ≤ Σp_i max_x Πg_i[h](x). For w0,w6,w7,k1 and the coldest 10⁻³ this gives 2.65 (k = 2) and 0.76 (k = 3), against 0.0457 and 0.0016 for the plain L² bound;
  for the five pieces w0,w6,w7,k1,k2 it gives 3.29 and 1.70, against 0.0718 and 0.0189. The maximum over the starting positions brings the hot peak back, and more pieces make it worse.
* This is five pieces. For 19 pieces neither ‖Πf_i/√m_i‖ nor ‖√m_iΠg_i‖ is known; the exact computation is as large as the original problem.

## 4. The high orders are not uniformly small

* **Block modes (THEOREM, session B; recomputed).** Take two cuts per axis. Functions invariant under these six cuts exist at arbitrarily high body order (for the outer cuts: functions of the pairing of the 24 wings).
  For words that use outer cuts only the remaining growth is 13.3485 per unit of cost against 20.7305. The norm of T₃₅ on them is 2.04·10⁻⁷, rate 0.6439 (asymptotically 0.5022).
* *Elementary proof of the floor (THEOREM up to double-precision arithmetic; `blocknorm.py`).* Let v be the indicator of the orbit O of the solved cube under the six outer cuts (|O| = 4.3252·10¹⁹ positions, the 3×3×3 group).
  All matrix elements are ≥ 0 and words of outer cuts only map O to O, so ⟨v,T₃₅v⟩/|v|² ≥ share of these words = 2.1645·10⁻⁷. The part of v in functions of ≤ k pieces has relative squared norm ≤ dim V_{≤k}·|O|/N, with dim V_{≤k} ≤ Σ_{j≤k} C(55,j)23ʲ
  (reproducing kernel, transitive action), and ‖T₃₅‖ ≤ 1. So ‖T₃₅|_{V>k}‖ ≥ 2.16·10⁻⁷ for k ≤ 6 and ≥ 2.12·10⁻⁷ for k = 7 (for k ≥ 8 the dimension estimate is too coarse).
* Hence ‖T₃₅|_{V≥k}‖ ≥ 2.0·10⁻⁷ for every k up to the largest order of these functions. Raising the exact order k never brings the rate below 0.64 (D = 35).
* So V_{≥5} can be neglected only if ‖Πf₁₇‖ is certified, k ≥ 8 or so, and the block modes are put into the exact part. For the outer cuts that part is small: the functions bi-invariant under outer turns form the Hecke algebra of
  (S₂₄, Z₂≀S₁₂) with 77 double cosets.

## 5. An information barrier for single positions

**Theorem 2 (THEOREM).** Let V_{≤k} be the functions of at most k pieces, K its reproducing kernel with respect to u (K(x,x) = dim V_{≤k} on a transitive Q), and let r > 0. For every q there is a density r′ ≥ 0 with exactly the same marginals on
every set of ≤ k pieces and r′(q) ≥ min r·(|Q|/dim V_{≤k} − 1).

*Proof.* r′ = r + t(|Q|δ_q − K(·,q)) changes no marginal of ≤ k pieces. |K(x,q)| ≤ dim V_{≤k}, so r′ ≥ 0 for t = min r/dim V_{≤k}, and r′(q) ≥ t(|Q| − dim V_{≤k}). ∎

So exact marginals of ≤ k pieces together with positivity never bound r at a single position from above (|Q|/dim V_{≤k} ≈ 4·10¹² for 12W+7K, k = 4). Any certificate must use an average over many positions, or dynamical information. The same holds with the sign rule of
PROOF_006 added (replace the point mass by the form |δ_o+δ_q⟩⟨δ_o+δ_q| on the complement of V_{≤k}).

## 6. Consequences

1. "Exact orders ≤ 4 + norm bound for the rest" cannot prove OBTM ≥ 36, for a point target (§1, §5) or for a dense weight with the known norms (§2, §4).
2. A true statement of this type needs a dense weight, a positive model m of the half-depth law and a certified value of Σp_i‖Πf_i/√m_i‖₂². That value is a weighted count of closed words of cost ≈ 34 on > 10¹² states. OPEN.
3. Averaged over all start placements, the return density on a wings and b corners at cost 34 is E_w[(fix_W)_a·3^b·(fix_K)_b]: sampled 1.20 (4W), 1.40±0.06 (6W), 1.54±0.06 (4W+2K), 1.79±0.2 (5W+2K) (`fixpt.cpp`, 5·10⁶ words). The solved start is hotter
   (2.4 for a touching 4W+1K set).
