# Preregistration of test 2 (written and committed before the data are drawn)

Date (UTC): 2026-12-26T06:12

**Hypothesis under test (H0):** every 4x4x4 position has OBTM distance <= 35.

**Consequence of H0.** Every position x has N(x) >= 1, where N(x) is the number of canonical OBTM words of cost
<= 35 that reach x. So for every fixed function g >= 0 on positions,

  E_words[g] >= theta * E_uniform[g],   theta = N/|L<=35| = 1/2.2571142498 = 0.443044...

**Statistic, fixed now.**
* L(x) is the pair-model log-energy of `mcF.cpp` with `data/energy_D35.bin.gz`.
* s(x) is the quadratic score with the coefficients in `data/final_fit.npz` (features `phi` of `fit2.py`).
* g(x) = max(0, 0.443 - exp(s(x))) if L(x) <= -0.75, and 0 otherwise. So 0 <= g <= 0.443.

**Samples.** 5 chunks of 10^8 words (seeds 201-205, mode 0) and 5 chunks of 10^8 uniform positions (seeds 301-305,
mode 1). No other seeds, no early stopping. All ten chunks are used whatever they show.

**Decision.** D = mean_words(g) - theta * mean_uniform(g). H0 predicts D >= 0. Report D, its standard error, z, and a
rigorous Bernstein bound for the p-value.

**Earlier looks, for the record.**
* Test 1 (preregistered thresholds L <= -1.18 and L <= -1.10, 10^8 + 10^8 samples, seeds 101/102) did **not** reject
  H0: ratios 0.4324 +- 0.0080 and 0.4437 +- 0.0042 against 0.4430 (`output/mc_cert_*.txt`).
* The score was trained on 4*10^7 + 4*10^7 samples (seeds 21/22). Two-fold held-out z was about -2.3 per 2*10^7.

A rejection would be statistical evidence, not a proof. It would not establish OBTM >= 36 as a theorem.
