# CLAUDE_EXP_011 — Does relation pruning act uniformly across corner fibers?

FA_005 estimated the relation-pruned BTM count in the best corner fiber, ≈ 13·F, by
assuming that pruning removes the same fraction of words in every corner fiber. This
experiment tests that assumption.

## Method

* `fiberprune.cpp` runs a dynamic program over the product of
  1. the Aho–Corasick automaton of the R-free language (EXP_006), and
  2. a corner quotient on which syllables act well-definedly.
* The quotient fits in memory with the weight-4 BTM automaton (19,671 states), which
  the full corner state (3,674,160) does not. Two quotients are used:
  * `ORI`: for each non-anchor corner slot, the axis of the facelet that holds the
    cubie's home-x sticker (729 reachable states);
  * `PERM`: the permutation of the 7 non-anchor cubies (5,040 states).
* Well-definedness of each quotient is checked on 800,000 random (state, syllable)
  pairs. Quotient states, representatives and action tables come from BFS on the
  96-sticker model of EXP_004.
* The DP runs twice:
  1. with no patterns, which gives all alternating words per quotient fiber;
  2. with the minimal reducible words of weight ≤ WP from the EXP_004 relation file.
* For cumulative weight ≤ D the program reports:
  * the global pruned/unpruned ratio;
  * the same ratio in the fiber with the fewest unpruned words;
  * the same ratio for the lowest and highest 1% of fibers.
* Arithmetic is double precision. The results are EXPERIMENTAL EVIDENCE; the
  qualitative conclusion does not depend on the last digits.

**Checks.**
* `T_d = g_d` for d ≤ WP.
* `A_d` agrees with EXP_004.
* The global ratio at D = 30 equals EXP_006's exact value (0.819087 for BTM, WP = 4).

## Results (BTM, WP = 4)

| quotient | D | global ratio | fewest-word fiber: unpruned/mean | its ratio | ratio ÷ global | top 1% fibers ÷ global |
|---|---|---|---|---|---|---|
| ORI | 29 | 0.824974 | 0.7367 | 0.837584 | 1.0153 | 0.9462 |
| ORI | 30 | 0.819087 | 0.7607 | 0.830755 | **1.0142** | 0.9476 |
| ORI | 31 | 0.813242 | 0.7827 | 0.823930 | 1.0131 | 0.9492 |
| PERM | 29 | 0.824974 | 0.7547 | 0.838607 | 1.0165 | 0.9712 |
| PERM | 30 | 0.819087 | 0.7774 | 0.831639 | **1.0153** | 0.9732 |
| PERM | 31 | 0.813242 | 0.7981 | 0.824768 | 1.0142 | 0.9746 |

**Conclusion.** Both quotients agree: pruning is weaker in the hard fibers (the
fiber with the fewest words keeps about 1.5% more of its words than average) and
stronger in the easy ones. Runtimes: ORI 17 s; PERM 78 s, about 3.5 GB.
The uniform assumption of FA_005 is therefore optimistic for the best fiber, and the
true relation-pruned count there is above ≈ 13·F.

## Commands

```sh
g++ -O3 -march=native -fopenmp -std=c++17 fiberprune.cpp -o fiberprune
./fiberprune BTM ORI 4 31 btm5.minred.txt     # ~20 s, 0.5 GB
./fiberprune BTM PERM 4 31 btm5.minred.txt    # 3.2 GB
```

`btm5.minred.txt` is `certificates/CLAUDE_CERT_002_BTM_minred_w5.txt.gz` unzipped.
Outputs are in `../../results/CLAUDE_EXP_011_*.txt`.
