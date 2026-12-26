# CLAUDE_EXP_016 — colouring quotients in two anchor frames (OBTM 36)

**Question (OP-1).** The counting bound OBTM ≥ 36 needs a class of some coset space whose
words of cost ≤ 35 number less than its positions. The plain ratio is
R₃₅ = words/positions = 2.25711, so the class must have relative density below
1/R₃₅ = 0.443 (log −0.814). Before this experiment the best known value was 1.7639
(Gemini NEON: one wing next to the anchor corner × two opposite centre colours). Which
colouring quotients come closest, and how fast do the values improve as more pieces are
tracked?

**Status.** EXPERIMENTAL EVIDENCE (double-precision dynamic programs). No bound is
claimed. Every quotient tried FAILED to certify OBTM ≥ 36.

## Method

* `model.py`: an independent geometric model of the 4×4×4. Its atoms are 24 corner
  stickers, 24 wing places and 24 centre places. It provides layer turns, the 24
  rotations, and syllable costs for BTM, OBTM, SSTM and SSQTM.
* `mkgen.py`: writes `gen_<metric>.txt`. That file holds the place permutations of the
  12 layer turns (8 corner positions, 24 wings, 24 centres), the cost of every
  reduced syllable vector, and the place list.
* `qdp.cpp`: the exact-structure dynamic program, in floating point, over a colouring
  quotient.
  * A colouring is a 56-character string: 8 corner positions, 24 wings, 24 centres. Equal
    characters mean indistinguishable pieces.
  * The anchor frame is given by one layer per axis, and that layer is never turned.
  * Words are alternating-axis products of anchored syllables with the metric's costs. In
    each axis, a Horner scheme runs over the three free layers.
  * The program prints the reached classes, words/N (a check of R_d), and
    `BOUND RATIO = min_class count · classes / N`. A ratio below 1 would certify the bound.
  * `STATS` prints the distribution of log densities.
* `spec.py` builds colouring strings. `pairs.py` gives frame-free pair statistics, and
  `anchor.py` single-piece statistics in different frames. `wingkernel.py` gives the
  one-wing kernel and its first-order optimum.

**Frames.** A valid anchor is a visible piece on whose states the rotation group acts
simply transitively. Then every position has exactly one representative with that piece at
home. This is checked in the model: no non-trivial rotation fixes a corner sticker or a
wing place.

* The corner frame (layers 0,0,0) is the usual one.
* The wing frame (layers 0,0,1) fixes the wing at (−3,−3,−1). Every syllable becomes a
  rotation times a syllable that does not move the layer containing the anchor's home, at
  the same cost. Conjugating by rotations preserves the metric, so the usual normalisation
  argument applies unchanged.
* Centres cannot be anchors, because the four centres of a colour are indistinguishable.

In both valid frames `words/N = 2.257114` for OBTM d = 35, as it must be. Class sizes are
equal (N / reached classes), since the anchored group acts transitively on the reachable
target colourings.

**Free start.** For centres the start colouring is the solved one, grouped by face. For
wings and corners the start is chosen through the colouring string.

## Checks

* Uniform: 2.257114 (OBTM 35) and 59.25538 (BTM 30), equal to the exact R_d.
* One labelled wing: 2.133526, equal to the earlier value 2.134.
* One centre colour: 2.106601, equal to the earlier value 2.107.
* Two opposite centre colours merged: 1.927213, equal to the earlier value 1.927.
* **Gemini's best quotient is reproduced independently**: corner frame, the wing at
  (−3,−3,−1) labelled, × centres of faces x− and x+ merged (17,651,304 classes):
  **1.763874** (Gemini: 1.7639).
* Every run's sum check is below 2·10⁻¹³.
* The results are in double precision only, so they are not certificates.

## Results (OBTM, d = 35; certification needs a ratio < 1)

| Frame | Tracked | Classes | Ratio |
|---|---|---:|---:|
| — | nothing | 1 | 2.257114 |
| corner | 1 wing | 24 | 2.133526 |
| corner | 2 wings, as an unordered set | 276 | 2.057325 |
| corner | one centre colour | 10,626 | 2.106601 |
| corner | centres x−, x+ merged (opposite pair) | 735,471 | 1.927213 |
| corner | adjacent pair merged | 735,471 | 2.083102 |
| corner | three faces at a corner vs the rest (12/12) | 2,704,156 | 2.040608 |
| corner | x−, x+, y− vs the rest | 2,704,156 | 2.033203 |
| wing | opposite pair (x or y) | 735,471 | **1.872274** |
| wing | opposite pair (z, parallel to the anchor's edge) | 735,471 | 1.903835 |
| wing | opposite pair × one corner position | 5,883,768 | 1.851197 |
| corner | wing 0 × one centre colour | 255,024 | 1.932428 |
| wing | one more wing (1, 2 or 8) × one centre colour | 244,398 | 1.988 – 2.003 |
| corner | 2 labelled wings × one centre colour | 5,865,552 | 1.850009 |
| corner | wing 0 × opposite pair x (Gemini) | 17,651,304 | **1.763874** |
| corner | wing 0 × opposite pair z | 17,651,304 | 1.793284 |
| wing | wing 1 × opposite pair x | 16,915,833 | 1.810513 |
| wing | wing 2 × opposite pair x | 16,915,833 | 1.818997 |
| corner | centres x−, x+ as two colours | 51,482,970 | 1.812033 |
| wing | centres x−, x+ as two colours | 51,482,970 | **1.752962** |

Wing indices follow the place list in `gen_OBTM.txt`. Wing 0 is (−3,−3,−1), next to the
anchor corner, and wing 1 is its partner on the same edge.

## Findings

1. **The wing frame is a free improvement at fixed size.** With the same 735,471 centre
   classes it gives 1.8723 instead of 1.9272. Fixing a wing gives the centres a
   single-piece signal that they lack in the corner frame. In the corner frame the
   corner–centre pair statistics are uniform to 10⁻⁵ (`pairs.py`), while wing–centre
   pairs carry χ² ≈ 2·10⁻⁴ per pair.

2. **Combining the corner frame with a labelled wing is better still.** At about 17·10⁶
   classes, the corner frame with one labelled wing beats the wing frame with an extra
   wing (1.7639 against 1.81). The corner–wing pair signal (χ² ≈ 2.9·10⁻⁴ per pair) is
   stronger than the wing–wing signal (8.9·10⁻⁵).

3. **Wing–centre cross terms are super-additive, but small.**
   * Wing 0 alone gives a log deficit of −0.0563 and the opposite pair alone −0.1580.
     The sum is −0.2143, while together they give −0.2468.
   * Two wings with one centre colour show the same: −0.1734 additive against −0.1990
     joint.
   * This is about 0.004 of log deficit per (labelled wing, tracked centre) pair.

4. **Diminishing returns per tracked piece.** For labelled wings in the corner frame the
   log deficits are −0.056, −0.105, −0.143, −0.170, −0.191 (1 to 5 wings). The increments
   shrink by a factor of about 0.75 per wing.

5. **Gaussian extreme-value heuristic: FAILED as a predictor.** The log densities are
   strongly skewed.
   * The upper tail is long: classes near "home" reach densities of e^6.5.
   * The lower tail is short: the minimum is close to the 10⁻⁴ quantile.
   * So `mean − sd·√(2 ln S)` overestimates the attainable deficit by a factor of 2 to 4
     (opposite pair: predicted −0.62, actual −0.158).
   * The total-variation distance is also not the floor: 1 − ρ_min ≈ 4·TV.
   * See the `STATS` lines in `output_small.txt`.

## Extrapolation (CONJECTURE, not evidence of impossibility)

Fit an additive model to the measured values:

* singles: −0.056 for the first labelled wing, with increments decaying by a factor of
  about 0.75 per further wing; −0.158 for an opposite centre pair;
* cross terms: −0.004 per labelled wing and tracked centre.

The smallest space for which this crude linear model reaches −0.814 has 10 labelled wings ×
12 tracked centres, about 2·10¹⁹ classes; the fit is extrapolated far beyond the data. Feasible sizes stay near ratio 1.6: about 4·10⁸ classes in double
precision on a 51 GB machine, for example 2 labelled wings × the opposite pair. This is
consistent with Stanwood's rigorous negatives (quotient groups below 24! elements and
additive weights fail for OBTM 36), and it extends them heuristically to colouring coset
spaces of computable size. It does not rule out other coset spaces, weights or
non-counting proofs.

## Reproduce

```sh
g++ -O3 -march=native -fopenmp -o qdp qdp.cpp
./qdp gen_OBTM.txt 35 0 0 0 $(python3 spec.py aaaaaaaa 0:w aabbbb)   # Gemini's quotient, 17.6M classes
./qdp gen_OBTM.txt 35 0 0 1 $(python3 spec.py aaaaaaaa - aabbbb)     # wing frame, 735k classes
```

`python3 mkgen.py OBTM` regenerates `gen_OBTM.txt` from `model.py`.

Times on four cores: about 20 s per 735k classes and 3 min per 5.9M classes. The 17.6M runs
took 13–14 min with two threads each on the Colab High-RAM CPU runtime (8 cores,
51 GB). The 51M runs ran there with four threads each.

The Colab runs used `qdp.cpp` with SHA-256 `12aa091e…d302`, which is identical except that it
has no `STATS` block. The file here has `2ce13423…4962`.
