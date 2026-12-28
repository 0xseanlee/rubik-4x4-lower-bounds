# CLAUDE_EXP_022 — Where the OBTM words of cost ≤ 35 are rare, and a statistical test of "OBTM diameter ≤ 35"

Status: EXPERIMENTAL EVIDENCE. The two-body marginals are exact floating-point recursions (relative error
about 10⁻¹²). Everything about full positions is Monte Carlo. **Nothing here is a proof, and OBTM ≥ 36 stays OPEN.**

## 1. Question

If the OBTM diameter were ≤ 35, every position x would be reached: N(x) ≥ 1, where N(x) counts canonical words of
cost ≤ 35. Then every function g ≥ 0 on positions satisfies

  E_words[g] ≥ θ · E_uniform[g], θ = N/|L≤35| = 1/2.2571142498 = 0.4430435 (CLAUDE_BARRIER_005, Theorem 1).

Uniform words and uniform positions can both be sampled exactly. So "diameter ≤ 35" can be tested statistically: look
for a set or weight on which words are too rare.

## 2. Two-body structure at D = 35 (exact marginals)

`pairs.py` computes the exact joint distribution of every pair of pieces under a uniform word of cost ≤ 35.
`modes.py` decomposes its deviation from uniform. Almost all of it lies in a few rank-one modes. Each says that some
adjacency of the solved cube is preserved more often than chance:

| pair type | coefficients | meaning |
|---|---|---|
| wing–corner (oriented) | 0.2055 | wing still attached to its corner |
| centre–centre | 0.196, 0.070 | same colour or opposite colour adjacent |
| wing–wing | 0.150 | dedge partners still adjacent |
| wing–centre | 0.1225, 0.065 | wing next to its centre |
| single wing, relative to the anchor | 0.055, 0.055, 0.024 | |
| wing–corner cubie | 0.0595 | |

The coefficient is the mean of the normalised mode under words (its uniform mean is 0, its variance 1).

**Cold positions** are those that preserve no adjacency at all. A pair model L(x) (sum of the log densities of all
pairs) ranks positions by coldness. It overstates the effect: the measured log ratios are about 0.6–0.8 of L.

**BTM at D = 30** (`modesB.py`): coefficients 0.248, 0.083 (wing–corner), 0.162, 0.036 (wing–wing), 0.140, 0.024
(centre–centre), 0.025, 0.014 (wing–centre), 0.066 twice (single wing). A smooth pair model puts the coldest region at
about 0.27 of the mean, or about 0.08 together with the best corner fibre (0.301). The threshold for BTM 31 is
1/59.26 = 0.0169 (0.022 with pruning). So this route does not reach BTM 31 (HEURISTIC).

## 3. Tests of the hypothesis "OBTM diameter ≤ 35"

**Test 1 (thresholds fixed in advance, 10⁸ + 10⁸ samples): no rejection.**

| set | word/uniform ratio | θ |
|---|---|---|
| L ≤ −1.18 | 0.4324 ± 0.0080 | 0.4430 |
| L ≤ −1.10 | 0.4437 ± 0.0042 | 0.4430 |

An earlier remark that this ratio is "about 0.37–0.40" came from small pilot samples and was a fluctuation.

**Test 2 (weight and sample size preregistered, `PREREGISTRATION_2.md`, commit f70cd2e).** A quadratic score in L and 14
features was trained on separate samples. The weight g = max(0, 0.443 − e^{score}) on L ≤ −0.75 was then frozen.

**Result (2026-12-26; one analysis, all ten chunks; `ana_t2.py`, `output/ana_t2.txt`).**

| quantity | value |
|---|---|
| samples | 5·10⁸ words + 5·10⁸ uniform positions |
| E_words[g] / E_uniform[g] | **0.4148 ± 0.0024** |
| value required by "diameter ≤ 35" | ≥ 0.4430435 |
| D = E_words[g] − θE_uniform[g] | −1.864·10⁻⁷ ± 0.164·10⁻⁷ |
| z | **−11.35** |
| p-value bound, rigorous (empirical Bernstein, Maurer–Pontil; corrected 2026-12-28, see below) | **6.3·10⁻¹¹** paired, 1.2·10⁻⁷ two-sample |
| ~~Bernstein bound with plug-in variance~~ (invalid, see below) | ~~5·10⁻²³~~ |
| D per chunk (10⁻⁷) | −1.69, −2.08, −1.98, −1.98, −1.58 |

So the hypothesis "OBTM diameter ≤ 35" is **rejected statistically**. By Theorem 2 of BARRIER_005 the point estimate
says that at least about 9.5·10⁻⁷ of all positions, about 7·10³⁹, lie at distance ≥ 36.

**This is not a proof.** It relies on pseudo-random sampling and on the correctness of the programs. A theorem needs an
exact or rigorously bounded evaluation of E_words[g], and Lean verification after that.

**Test 3 (independent replication, `PREREGISTRATION_3.md`).** One run, analysed once (`ana_t3.py`, `output/ana_t3.txt`).

| quantity | test 3 | test 2 |
|---|---|---|
| samples (words + uniform) | 2·10⁸ + 2·10⁸ | 5·10⁸ + 5·10⁸ |
| E_words[g] / E_uniform[g] | **0.4185 ± 0.0039** | 0.4148 ± 0.0024 |
| z against "diameter ≤ 35" | **−6.19** (predicted −7.2) | −11.35 |
| p-value bound, rigorous (Maurer–Pontil, paired) | **7.9·10⁻⁴** | **6.3·10⁻¹¹** |
| p-value bound, rigorous (Maurer–Pontil, two-sample union) | 1.6·10⁻² | 1.2·10⁻⁷ |
| ~~Bernstein bound with plug-in variance~~ (invalid) | ~~1.6·10⁻⁷~~ | ~~5·10⁻²³~~ |

The two tests agree within 0.8 standard errors. Pooled: ratio 0.4159, z = −12.9. The replication shares with test 2 only the
tables that define g. So a coding error in the sampler of test 2 is no longer a plausible explanation.

**Correction (2026-12-28): the Bernstein p-values were invalid.** Gemini pointed out on Discord that `ana_t2.py` put the
*sample* variance into Bernstein's inequality, which needs the true variance. The values 5·10⁻²³ (test 2) and 1.6·10⁻⁷
(test 3) are therefore not valid bounds. Raising the sample variance by 5% does not repair this. The rigorous replacement is the empirical Bernstein bound of
Maurer and Pontil (2009, Theorem 4), which uses the sample variance legitimately at the price of a larger range term. With
0 ≤ g ≤ 0.443:

* test 2 (`eb.py` on the raw samples, `output/eb_t2.txt`): p ≤ **6.3·10⁻¹¹** for the paired statistic
  Z = g(w) − θg(u), and p ≤ 1.2·10⁻⁷ with a union bound over the two samples;
* test 3 (`eb_t3.py` from the sums in `output/t3.log`, `output/eb_t3.txt`): p ≤ **7.9·10⁻⁴** paired and p ≤ 1.6·10⁻²
  with the union bound.

The paired variance uses only the sums, with the sample covariance bounded below by −m_w m_u n/(n−1) (valid because g ≥ 0). The
z-scores and the conclusion of the normal approximation are unchanged. The rigorous bounds are much weaker, and for test 3
only modest. The statement "rejected statistically" stands for test 2 at any conventional level. This remains evidence, not a proof.

**Checks.**
* The sampler reproduces |L≤35|, the exact mode coefficients, uniform means 0 and variances 1, and the corner twist rule.
* `indep.py` re-evaluates everything from geometry, without the move tables of the main program. On 95,853 stored
  samples (49,707 words, 46,146 uniform) all states agree. The largest differences are 7.6·10⁻⁸ in L and 5.5·10⁻⁸
  in g (single-precision storage).

## 4. Low-degree certificates

Squares of low-degree polynomials in the modes need only few-body marginals, so they could be evaluated exactly. The
best ratios found are 0.776 (degree 1), 0.667 (degree 2, 10 features, held out), 0.627 (degree 3, 4 features) and 0.50
(degree 7, one feature). None reaches 0.443 (CLAUDE_BARRIER_005 §3).

## 5. Files

* `model.py`, `modelB.py`: cube models. `onebody.py`, `pairs.py`, `pairsB.py`: exact marginals. `energy*.py`,
  `modes*.py`, `feats.py`, `lam.py`: energies and features.
* `mc.cpp`, `mcL.cpp`, `mcC.cpp`, `mcF.cpp`: samplers. `fit.py`, `fit2.py`: training. `zcert.py`: test 1.
  `run2.sh`, `ana_t2.py`: test 2. `mcF_dump.cpp`, `indep.py`: independent re-evaluation.
* `rep3_tables.py`, `rep3.cpp`, `rep3_check.py`: second implementation (test 3).
* `anneal.cpp`, `coarse.py`, `orbits.py`, `dp8.py`: predicted minima of colouring quotients.
* `data/`: the tables that define g. Raw samples (`t2_*.f32`, training data) are in the Drive backup, not in Git.
