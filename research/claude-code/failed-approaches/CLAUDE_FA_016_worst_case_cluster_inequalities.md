# CLAUDE_FA_016 — Worst-case inequalities between clusters (maximal correlation, Hölder) lose more than the clusters gain

Session of 2026-12-30, extended 2026-12-31. OBTM, D = 35. Label of the conclusion: FAILED at accessible cluster sizes (exact cluster densities, elementary inequalities). This is not evidence against OBTM ≥ 36.

**Idea.** Take disjoint clusters A₁,…,A_m small enough for an exact joint DP, one weight h_j per cluster with E_u h_j = 1, and prove E_w[Πh_j] < θ from single-cluster data plus one inequality for the dependence between clusters.

**Two natural inequalities.**
* Correlation: |E_w[h_Ah_B] − E_w h_A·E_w h_B| ≤ ρ(A,B)·sd(h_A)·sd(h_B) (PROOF_006, Theorem 4).
* Hölder / entropic independence: E_w[Πh_j] ≤ Π‖h_j‖_{L^p(P_{A_j})}, p = 1+s. It can hold for all h_j ≥ 0 only if s ≥ ρ(A,B) for every pair (expand h_j = 1+εφ_j to second order).

**Why they fail.**
1. *Tilts are steep.* A five-piece cluster (wings 6,8,4,2 + corner 1; 5,355,504 states) has Var_u(ln r) = 0.0091. A gain of 0.095 in −ln E_w[h] costs KL = 1.2, a gain of 0.215 costs KL = 9.5. The Hölder loss is about s·KL.
2. *Net result for six such clusters* (30 of the 31 wings and corners), best tilt for each s (`grid.py`):

| s | wings 6,8,4,2 + corner 1 | wings 2,5,3 + corners 0,2 |
|---|---|---|
| 0 (independence, not true) | 0.241 | 0.318 |
| 0.005 | 0.357 | 0.413 |
| 0.010 | 0.477 | 0.514 |
| 0.020 | 0.621 | 0.659 |
| 0.043 | 0.736 | 0.772 |

   Needed: < 0.4430 (all words) or < 0.4884 (pruned words), so s ≲ 0.0085 (0.0105).
3. *The true constants are larger.* Touching wing | corner sets have ρ ≈ 0.0195 (exact). Two clusters with a and b wings have ρ ≥ √(ab/((24−a)(24−b))) already under the **uniform** law, because two wings cannot share a slot: 0.043 for single wings, 0.2 for four and four.
   (Test functions Σg(x_i), Σg(x_j).)
4. The correlation inequality is worse for steep tilts: sd(h)² = e^{KL-type} grows exponentially. For wings 6,8,4,2 | corner 1 at r^{−128} plain Cauchy–Schwarz gives 0.36 against a true error of 4·10⁻⁵.

**What this does not say.** The clusters are almost independent for the weights of interest: true relative errors ≤ 4.3·10⁻⁵ (wings | corners) and ≤ 2.8·10⁻³ (wings | centre slots). Only inequalities that hold for *all* weights are too weak. A bound that uses the
smoothness of the backward functions (PROOF_006, Theorem 2) is not excluded.

## Update 2026-12-31: six real disjoint clusters

The table above uses six copies of one good cluster. Six **disjoint** clusters of four wings and one corner (30 of the 31 wings and corners; `six.cpp`, `grid6.py`) gain less. Coldest densities 0.7935 (three clusters) and 0.8350 (three clusters), product 0.2908.

| s | 0 | 0.002 | 0.004 | 0.005 | 0.0055 | 0.0075 | 0.010 | 0.020 |
|---|---|---|---|---|---|---|---|---|
| ratio of the six clusters | 0.293 | 0.344 | 0.400 | 0.426 | 0.440 | 0.489 | 0.541 | 0.667 |

* So the requirement is s ≲ 0.0055 (all words) or 0.0075 (pruned words), at a total KL of 45–58 nats. For s ≤ 0.002 the best tilts sit at the edge of the grid (80 nats, more than slot exclusion allows), so those columns are optimistic.
* The clusters themselves are almost independent. In 4·10⁷ random words and 4·10⁷ random admissible placements, E_w[Πh_j]/E_u[Πh_j] for h_j = r_j^{−β} is 0.8565, 0.7849, 0.7088, 0.656, 0.616 at β = 4, 8, 16, 24, 32 (errors 0.0002, 0.0003, 0.0008, 0.004, 0.016),
  against 0.8542, 0.7816, 0.7087, 0.661, 0.617 for the product of the exact single-cluster values (EXPERIMENTAL EVIDENCE). Slot exclusion changes E_w and E_u by the same factor (1.03 at β = 16, 1.3 at β = 32).
* With wings and corners only, moderate tilts do not reach the goal: 0.616 at a share of 10⁻⁴ of the positions. Centre colours are needed.

## Update 2026-12-31: exact low orders help, the plain norm for large sets does not

* If the terms with ≤ 2 pieces on one side are computed exactly, the constant for three pieces a side drops from 0.014–0.023 to 0.00006–0.00075 (PROOF_006, Theorem 7).
* This cannot be iterated naively. A telescoping over m clusters needs the norm between a cluster and the union of the others, or between two halves. For two halves of the wings the norm is at least ≈ 0.27, and removing functions of few pieces does not cure it
  (PROOF_006 §4.2: "all pairs of A paired" against "all pairs of B paired"). Label: FAILED for unrestricted L² norms between large sets; OPEN for weights of bounded height on cold positions.
