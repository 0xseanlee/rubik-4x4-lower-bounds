# FA_014 — Dense weights in the adjacency counts of the solved cube (OP-1b, OBTM 35)

Session of 2026-12-27. Data: `experiments/exp027_dense_weight_certificates/`. Proofs: PROOF_005.

**Tried.** A certificate for OBTM ≥ 36 of the form g(x) = H(n(x)) ≥ 0, where n(x) are the five counts of preserved adjacencies (corner–wing,
dedge, centre–centre, two wing–centre kinds). Needed: E_w[g]/E_u[g] < 0.4430435899 (0.4876 with relation pruning of weight ≤ 6).

**Outcome: FAILED.**

| degree of H | bodies | best ratio | ratio × 2.25711 | status |
|---|---|---|---|---|
| 2 | 4 | 0.8106098095 | 1.8296 | exact optimum (PROOF_005, Theorem 2) |
| 3 | 6 | in [0.8045723645, 0.8049756603] | ≥ 1.8160 | exact bracket (Theorem 2) |
| 4 | 8 | 0.724 | 1.634 | EXPERIMENTAL EVIDENCE (6.4·10⁹ + 6.4·10⁹ samples) |
| 5 | 10 | 0.716 | 1.617 | same |
| 6 | 12 | 0.673 | 1.520 | same |
| any function of the counts | 72 | coldest cells 0.531 ± 0.005, 0.539 ± 0.004, 0.544 ± 0.009 | ≥ 1.19 | same |

**Reading.** Even an arbitrary function of the counts stays near 0.53 (EXPERIMENTAL EVIDENCE). The colder weight of EXP_022 (0.415) also uses
non-adjacent pairs. So no refinement of this family can certify OBTM ≥ 36.

**Cost wall (exact evaluator `kdp.cpp`).** Orbits after symmetry: degree 2 ≤ 4·10⁴; degree 3 ≤ 2.4·10⁷ (88 s with 2 threads, 4.1 GB peak);
degree 4 up to 6.3·10⁹ (cw·wc1²·wc2), 2.9·10⁹ (cw²wc²), 8.5·10⁸ (cw³dd), 3.4·10⁸ (cw⁴). Degree 4 does not fit in 15 GB and would still give only
1.63.

**Other evaluable families, estimated only (ESTIMATES, not run, not checked independently).**
* det(I − tP) weights for corner–wing pairs (exact through Λᵏ⊗Λᵏ): gain at most about e^{−0.21}.
* Class indicator × conditional square: total logarithmic gain about 0.38–0.5; needed 0.718 (pruned) or 0.814.
* Supersolutions with terminal smoothing: loss about 0.28σ³ per cost unit, about 1 in total, larger than the available margin. The last ~5 units
  would need an exact many-body treatment. OPEN, no proof.
* Common frontier of all exactly evaluable families considered: logarithmic gain ≈ 0.21–0.25 at 10⁵ states, 0.35–0.40 at 10⁹–10¹⁰. Extrapolated,
  0.72 needs about 10¹⁸–10²⁰ states.

This is a limit of these certificates. It is not evidence that OBTM ≥ 36 is false.
