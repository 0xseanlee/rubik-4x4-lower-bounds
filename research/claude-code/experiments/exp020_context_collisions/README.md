# CLAUDE_EXP_020 — Joint relation pruning × colouring quotient; independent check of Gemini's H_C distances

Session of 2026-12-25, after the owner's priority override (60% OBTM ≥ 36, 35% BTM ≥ 31).

## Questions

1. **The ratio "about 1.59".** It was obtained by multiplying two separate results:
   * the best colouring quotient, 1.752962 (EXP_016);
   * the global pruning factor 0.9087 for relations of weight ≤ 6 (EXP_006).

   Do the two gains really multiply in the class that matters? Can the joint value be computed
   rigorously? (Owner's directive, point 1.)
2. **Gemini's H_C minimum distances** (GEMINI_PHASE4_EXP19_EXP21_REPORT, EXP20A). Are they
   right? H_C is the group of pure-centre elements that permute centre labels of equal colour.
   (Directive, point 3, and the 5% share for peer review.)
3. **Short visible collisions in arbitrary contexts.** This repeats CLAUDE_EXP_010 / FA_006
   with a separately written program, as a cross-check.

## Programs

* `jointprune.cpp` is `exp011_fiber_pruning/fiberprune.cpp` plus one more quotient, `CEN1`.
  `CEN1` records the set of centre places that hold the four labels of colour 0 (the x− face):
  10,626 classes, all of equal size.
  * The program runs a dynamic program over (Aho–Corasick automaton of the R-free language) ×
    (quotient class), once without patterns and once with the minimal reducible words of
    weight ≤ WP.
  * It prints the counting-bound ratio `min_c count_c · NQ / N` for both runs, together with
    `joint/product`. That is the pruned minimum divided by (unpruned minimum × global
    pruning factor).
  * Arithmetic: double precision. The output is EXPERIMENTAL EVIDENCE.
* `ctxvis.cpp` reads the least words of the labeled ball written by `exp004_labeled_ball/ball.cpp`
  (`*.least.bin`) and groups them by their corner and wing parts.
  * **Part 1.** Two least words `g_i`, `g_j` with equal corner and wing parts differ by a
    pure-centre element `τ = σ_j ∘ σ_i⁻¹`, where `σ` is the centre part (place → label).
    The program lists every such `τ ≠ 1` with cost bound `wt_i + wt_j` and keeps the minimum.
    It also records which `τ` preserve the solved colouring, that is, lie in `H_C`.
  * **Part 2.** For M random colourings κ (and for the solved one), it counts the least words
    that are visibly reducible after a prefix with centre colouring κ. These are words with a
    smaller word of equal corner and wing part and `κ∘σ` equal. It also counts the minimal ones:
    those whose last-syllable prefix (context κ) and first-syllable suffix (context after the
    first syllable) are not reducible in this sense.
  * `model.inc` is the sticker model of `ball.cpp`, extracted verbatim.

**Why Part 1 gives exact costs up to `C = 2W − L + 1`** (L = largest syllable cost, 3 in both
metrics). Let `τ` have cost `c ≤ C` and a geodesic word `x`. Split `x` after a prefix of weight
`a` with `c − W ≤ a ≤ W`. That interval holds `2W − c + 1 ≥ L` consecutive integers, and the
prefix weights of `x` rise in steps of at most L, so such a split exists. Both parts are then
elements of the ball `B(W)`, with equal corner and wing parts, so the pair appears in Part 1
with `wt_i + wt_j = c`. No pair gives less than the true cost.
* OBTM with W = 6: costs ≤ 10 are exact.
* BTM with W = 5: costs ≤ 8 are exact.

## Results

### 1. Joint pruning × quotient (OBTM, D = 35, quotient CEN1)

| relations used | global pruned/unpruned | ratio, unpruned | ratio, pruned (joint) | product of separate gains | joint / product |
|---|---:|---:|---:|---:|---:|
| none | 1 | 2.106601 | — | — | — |
| weight ≤ 3 | 0.993491 | 2.106601 | 2.093202 | 2.092889 | 1.000149 |
| weight ≤ 4 | 0.973701 | 2.106601 | 2.052164 | 2.051200 | 1.000470 |
| weight ≤ 5 | 0.936716 | 2.106601 | 1.975715 | 1.973287 | 1.001230 |

Checks:
* The unpruned value 2.106601 equals EXP_016's "one centre colour" value. That value came from a
  different program (`qdp.cpp`, colour-string model).
* The global factors at weight ≤ 4 and ≤ 5 equal EXP_006's exact cumulative ratios at d = 35,
  0.973701327 and 0.936716088. EXP_006 is a separate program that works without a quotient.
* Quotient well-definedness was checked on 800,000 random (state, syllable) pairs.

**Reading.**
* The two gains multiply almost exactly.
* In the class with the fewest words, pruning is slightly weaker than on average. The excess
  grows with the pattern weight: 1.5·10⁻⁴, then 4.7·10⁻⁴, then 1.23·10⁻³.
* The minimum is attained in the same class (8678) with and without pruning.
* If the excess keeps growing by a factor of about 3 per unit of pattern weight, it would be
  about 0.3–0.4% at weight ≤ 6. That is an extrapolation and was not computed: the product
  automaton × CEN1 at weight ≤ 6 has 2.5·10⁹ states per layer.
* EXP_011 found the same direction for BTM corner fibers, there at about 1.5%.

### 2. H_C distances (labeled balls OBTM W = 6, BTM W = 5)

The balls were recomputed on Colab with `ball.cpp`. Every shell `g_w` agrees with EXP_004. The
minimal-reducible files reproduce `CLAUDE_CERT_001` and `CLAUDE_CERT_002` byte for byte
(SHA-256 `3dea4c5c…` and `913ea69e…`).

**OBTM** (1,743,101 corner+wing groups of size ≥ 2; exact for cost ≤ 10):

| cost | pure-centre elements | of which in H_C |
|---:|---:|---:|
| ≤ 7 | 0 | 0 |
| 8 | 1,011 | 0 |
| 9 | 2,610 | 0 |
| 10 | 17,037 | **30** (27 of type 2⁴, 3 of type 2⁸) |

This agrees with Gemini's EXP20A: no non-trivial element of H_C up to cost 9, exactly 30 at cost
10, with the same cycle types. **INDEPENDENTLY REPRODUCED.**

**BTM** (16,883,749 groups, 2.28·10⁹ pairs; exact for cost ≤ 8):

| cost | pure-centre elements | in H_C (this cost) | in H_C (cost ≤ this) |
|---:|---:|---:|---:|
| 4 | 405 | 0 | 0 |
| 5 | 1,629 | 3 (2⁴) | 3 |
| 6 | 27,987 | 15 (12 of 2⁴, 3 of 2⁸) | 18 |
| 7 | 350,947 | 12 (4⁴2⁴) | 30 |
| 8 | 5,354,041 | 79 (36 of 2⁴, 1 of 2¹², 30 of 4², 12 of 4⁴) | 109 |

* The minimum distance 5 and Gemini's four numbers 3, 18, 30, 109 are reproduced.
* However, Gemini's numbers are the **cumulative** counts (cost ≤ c). The report lists them
  as counts "by BTM cost", and Gemini's type split "cost 6: 15 of [2⁴], 3 of [2⁸]" is the
  cumulative split up to cost 6. The involution count 55 is also cumulative:
  3 + 15 + 0 + 37 = 55.
* The exact counts at each cost are 3, 15, 12 and 79.
* No pure-centre element of BTM cost ≤ 3 exists (W = 3 run, exact to cost 4).

### 3. Short visible collisions in random contexts (cross-check of EXP_010)

OBTM, W = 6, M = 400 uniform random colourings; fraction of `g_w`:

| w | visibly reducible | minimal |
|---:|---:|---:|
| 4 | 3.6·10⁻⁷ | 3.6·10⁻⁷ |
| 5 | 2.5·10⁻⁶ | 1.6·10⁻⁶ |
| 6 | 6.6·10⁻⁶ | 2.0·10⁻⁶ |

* Solved context: 804 and 49,095 visibly reducible words at w = 5 and 6. These equal
  `g_w − vis_w` of EXP_004.
* Summed over w ≤ 6, the minimal ones give a density of about 5·10⁻⁶ per unit of weight
  (`Σ minimal_w / 20.67^w`). Over 35 units this changes the count by about 0.02%.
* This agrees with FA_006: short centre-colour coincidences cannot help.
* The solved context is special. Face-internal centre permutations are invisible there, so its
  rate is 64 times (w = 5) and 72 times (w = 6) the random-context rate.

## Conclusions (labels as in PROOF_LEDGER)

* EXPERIMENTAL EVIDENCE: relation pruning and colouring quotients combine almost exactly
  multiplicatively, with a small loss in the hardest class. The value "≈ 1.59" is therefore what
  the full joint computation would give, to within about 0.5%. It is above 1 and certifies
  nothing.
* A rigorous joint value at the full size cannot be computed here:
  * the automaton for weight ≤ 6 has 238,927 states and the quotient 51,482,970 classes;
  * the dynamic program would hold 1.2·10¹³ states per layer (98 TB in double precision) and
    keeps four layers, because syllables cost up to 3;
  * the wing-frame quotient would also need relation lists recomputed in the wing frame.

  See FA_010.
* INDEPENDENTLY REPRODUCED: Gemini's OBTM H_C distance (none ≤ 9, 30 at 10) and BTM minimum
  distance 5. Gemini's BTM per-cost numbers are cumulative, and should be read that way.

## Commands

```sh
g++ -O3 -march=native -std=c++17 ../exp004_labeled_ball/ball.cpp -o ball
g++ -O3 -march=native -fopenmp -std=c++17 ctxvis.cpp -o ctxvis
g++ -O3 -march=native -fopenmp -std=c++17 jointprune.cpp -o jointprune
./ball OBTM 6 0 obtm6 && ./ctxvis OBTM 6 obtm6.least.bin 400 20261225   # 108 s + 75 s, Colab
./ball BTM 5 0 btm5   && ./ctxvis BTM 5 btm5.least.bin 0 20261225       # 113 s + 423 s, Colab
./jointprune OBTM CEN1 3 35 obtm6.minred.txt     # 9 s, 4 threads
./jointprune OBTM CEN1 4 35 obtm6.minred.txt     # local, 4 threads
./jointprune OBTM CEN1 5 35 obtm6.minred.txt     # Colab, 8 threads, 167 s, 5.5 GB
```

Outputs: `../../results/CLAUDE_EXP_020_*.txt`.
