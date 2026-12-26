# CLAUDE_EXP_025 — Exact joint counts: relation pruning × lazy quotients (OBTM, D = 35)

Question: do the gain of relation pruning and the gain of a quotient multiply? Multiplied marginal ratios are not joint counts, so
the joint count is computed.

**Method.**
* The automaton of accepted words (no minimal relation of weight ≤ w as a factor) is minimised first (Moore refinement over the
  complete accepting language). States: 196 → 9 (w = 3), 616 → 98 (w = 4), 16,294 → 3,731 (w = 5), 238,927 → 27,623 (w = 6).
* The recursion runs on (automaton state) × (class of the quotient) for all costs ≤ 35, in floating point. Run the binary on
  (`CEN1`, `CEN2`, `WING8`) × w.
* Each run also gives the unpruned count from the same program, and checks 800,000 random actions for well-definedness.

| program | storage | use |
|---|---|---|
| `joint8.cpp` | double | w ≤ 4, all quotients |
| `joint8d.cpp` | double, with table dump | tables for EXP_023 |
| `joint8f.cpp` | single precision with scaled layers, sums in double | w = 6, CEN1 |

**Results.** Ratio = min over classes of (words in class)·(classes)/N.

| quotient | classes | w | unpruned | pruned (joint) | product of marginals | joint/product |
|---|---|---|---|---|---|---|
| CEN1 (one centre colour) | 10,626 | 4 | 2.106601 | 2.052164 | 2.051200 | 1.000470 |
| CEN2 ({x-axis centres \| rest}) | 735,471 | 3 | 1.927213 | 1.915334 | 1.914668 | 1.000348 |
| CEN2 | 735,471 | 4 | 1.927213 | 1.878844 | 1.876530 | 1.001233 |
| WING8 (eight wings with \|y\| = 1) | 735,471 | 3 | 1.954415 | 1.941430 | 1.941693 | 0.999864 |
| WING8 | 735,471 | 4 | 1.954415 | 1.902216 | 1.903016 | 0.999580 |
| CEN1 | 10,626 | 6 | 2.106601 | 1.917836 | 1.914163 | 1.001919 |

**Reading.** The joint value differs from the product by at most 0.19%, in both directions (below the product for the
wings, above it for the centres). Nothing here comes near 1.

* The CEN1, w = 4 row reproduces EXP_020, which used a different program.
* A first run of CEN1 with w = 6 in double precision was killed for lack of memory. It was repeated in single precision. The
  single-precision program gives the same six decimals as the double one on CEN1, w = 4.
* `obtm6.minred.txt` (the relations) comes from EXP_006.
