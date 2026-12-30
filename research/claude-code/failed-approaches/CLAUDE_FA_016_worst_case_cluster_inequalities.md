# CLAUDE_FA_016 — Worst-case inequalities between clusters (maximal correlation, Hölder) lose more than the clusters gain

Session of 2026-12-30. OBTM, D = 35. Label of the conclusion: FAILED at accessible cluster sizes (exact cluster densities, elementary inequalities). This is not evidence against OBTM ≥ 36.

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
