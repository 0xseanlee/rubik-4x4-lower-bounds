# CLAUDE_EXP_028 — corner-class counting beyond the 4×4×4 targets: two candidate lower bounds

**Status (2026-12-28).**
* **Candidate A**, 5×5×5 in the single-slice quarter-turn metric with the middle layer allowed: some position needs **at
  least 55** moves.
* **Candidate B**, 4×4×4 supercube (all 24 centres distinguishable) in the block-turn metric: some position needs **at
  least 35** moves.
* Both rest on exact integers from one program (CRT over several primes below 2⁶¹). A second program, written
  independently, agrees on all 3,674,160 class counts modulo one or two 31-bit primes. They are COMPUTATIONALLY CERTIFIED
  candidates. They are **not** checked in Lean and are **not** publishable under the repository's rule until they are.
* **Novelty is not established.** We found no earlier value in the sources we could read. Rokicki's 2011 n×n×n table on
  forum.cubeman.org (node 236) did not load (HTTP 503) and may contain one.
* Neither result says anything about the open 4×4×4 targets OBTM ≥ 36, BTM ≥ 31 or SSQTM ≥ 39.

## 1. Setting

Positions of the n×n×n cube are taken modulo whole-cube rotation, with coloured centres. Their number N(n) is the
standard count: 8!·3⁷·12!·2¹⁰·24!^((n−3)/2)·(24!/4!⁶)^((n−1)(n−3)/4) for odd n, and
7!·3⁶·24!^(n/2−1)·(24!/4!⁶)^((n/2−1)²) for even n.

A syllable on one axis is a vector of n layer exponents in Z₄ modulo the all-ones vector. Its cost in the seven metrics:

| Metric | Cost of a syllable |
|---|---|
| SSTM / SSQTM | turns of single layers (any layer, the middle layer of an odd cube included), half turns cost 1 / 2; minimum over the free shift |
| OBTM / OBQTM | number of nonzero interface differences / their quarter-turn lengths |
| BTM / BQTM | block turns of contiguous layers (minimum number of zero-sum groups); BQTM with quarter turns |
| ATM | 1 |

`gens.py` builds the tables. Run as a program, it checks them against a breadth-first search over each metric's generators for n = 3, 4, 5: **PASS**.

Canonical words alternate axes. Every position at distance ≤ D is the endpoint of a canonical word of cost ≤ D, because
merging two syllables on one axis never raises the cost. Anchor the DBL corner. The 3,674,160 corner states split the
positions into classes of equal size N(n)/3,674,160. The rotation group acts transitively, and the corner map is
equivariant with fibres of equal size. A syllable acts on the corner state only through d_n − d₁. If a class receives fewer
words of cost ≤ D than it has positions, some position needs at least D + 1 moves.

**Parity.** For SSQTM on even n, and for OBQTM, the length parity is a function of the position and is used. For odd n with middle-layer
turns, no such invariant exists modulo rotation: wing parity ⊕ midge parity flips with every quarter turn, but a quarter
rotation of the whole cube flips it too. No parity is used there. The argument does not need one.

## 2. Plain counting (`count.py`, `logs/plain_counting_n2_12.log`)

The first budget at which words ≥ positions, with r = words/positions there:

| n | SSTM | OBTM | BTM | SSQTM | OBQTM | BQTM | ATM |
|---|---|---|---|---|---|---|---|
| 4 | 32 (1.722) | 35 (2.257) | 29 (1.549) | 37 (28.34) | 41 (81.76) | 33 (23.6) | 22 (3.299) |
| 5 | 49 (34.28) | 52 (10.63) | 42 (61.74) | **54 (1.960)** | 59 (51.71) | 46 (36.17) | 28 (34.46) |
| 6 | 72 (26.96) | 75 (1.604) | 59 (33.19) | 81 (520.8) | 85 (60.02) | 64 (6.08) | 36 |
| 7 | 95 (29.53) | 99 (28.15) | 75 (3.466) | 105 (4.59) | 111 (397.6) | 82 (35.21) | 41 (2.142) |
| 8 | 124 (8.938) | 128 (2.368) | 96 (3.422) | 138 (227.9) | 143 (81.27) | 104 (4.772) | 49 |

The log covers n = 2…12. For n = 4 the values agree with those quoted from Rokicki's 2011 table (BTM 29, SSTM 32, OBTM 35, SSQTM 37) and with Hoey's OBQTM 41. Plain counting gives "≥ value", the
budget at which the words first reach N.

## 3. Corner classes

`cls.cpp` gives class counts in double precision. `exact.cpp` and `run_exact.py` give exact integers by CRT over primes
below 2⁶¹, with the total word count checked modulo every prime. `indep.py` is the second program: per-axis tables by
breadth-first search, its own corner encoding, and a push recursion modulo a 31-bit prime.

### Candidate A — 5×5×5, SSQTM, D = 54 (`logs/exact_ssqtm5_54.log`)

* Positions per class: 24·12!·2¹⁰·24!·(24!/4!⁶)² = 76989282523826359368176762336738282571561317957212569600000000000000.
* Coldest classes 1191830 and 123080: **71595869556040761583968063192464278400061397052022312630515675430912** words of
  cost ≤ 54, ratio **0.929945925**. So some position needs ≥ 55 moves.
* Class 5320: ratio 0.979161967. The total word count is checked modulo all 5 primes.
* Syllables per axis by cost and far-face turn r = 0…3: cost 1: 6 2 0 2; cost 2: 17 12 4 12; cost 3: 24 26 24 26;
  cost 4: 16 24 36 24.

### Candidate B — 4×4×4 supercube, BTM, D = 34 (`logs/exact_super_btm4_34.log`)

* Positions per class: 24!²/2 = 192478109606665638469868501076483558604800000000. Centre parity equals corner parity;
  wing parity is free.
* Class 313880: **111581655257588020896225542538741647329654957982** words of cost ≤ 34, ratio **0.579710885**. So some
  position needs ≥ 35 moves. Plain counting gives 34 (r = 1.3276).
* Classes 39366 (0.596800) and 123080 (0.658729) also certify.

### Checks

* **Second program.** `cmp_all.py` dumps all class counts of the exact program modulo the same primes and compares them
  as multisets with `indep.py`. They agree for B modulo 2³¹ − 1, and for A modulo 2³¹ − 1 and 2147483629 (`logs/i_*.log`).
  The residues of the two minima occur 8 times (A) and 48 times (B), consistent with the cube's symmetry.
* **Model check.** `bfs5.cpp` moves real stickers and counts positions modulo rotation. For the 5×5×5 SSQTM it finds 30, 735
  and 17,700 new positions at depths 1–3, equal to the canonical word counts, and 425,147 ≤ 426,450 at depth 4. Same for
  the 4×4×4 BTM and SSTM through depth 3.
* **Third program for B.** The corner-state recursion `fullf` of EXP_017 (`../exp017_small_corner_cosets/fullf.cpp`, own
  corner model) gives min/class = 0.5797108850 and mean 1.32759 at BTM 34.
* All seven 4×4×4 corner-class figures of the ordinary cube are reproduced by `cls`: SSTM 0.59785, BTM 0.41479,
  OBTM 2.24820, SSQTM 5.41151 (10.31016 with parity), OBQTM 5.65518, ATM 2.06373.

### Where corner classes do not help (`logs/corner_classes_survey.log`, `logs/supercube_*.log`)

* The other cases with r < 4 stay above 1 after the corner factor f (class minimum over mean):
  * 6×6×6 OBTM: 1.604, f = 1.000;
  * 7×7×7 BTM: 1.974; 7×7×7 ATM: 2.107;
  * 8×8×8 BTM: 2.288;
  * the remaining cases with r < 4 for n ≤ 12 (`logs/corner_classes_survey2.log`) all stay above 1:
    * OBTM 8, 10, 12 (f = 1);
    * SSTM 9: 2.478; SSQTM 9: 2.975;
    * BQTM 10: 1.523, the closest; BQTM 11: 3.130; BQTM 12: 2.691.
  OBTM corner factors are close to 1 throughout, as for the 4×4×4 (2.2482 against 2.257).
* Without middle-layer turns (odd n, centres fixed) the 5×5×5 SSQTM count is 51.7 at its counting budget 59, and 41.9
  with corner classes.
* Supercube, other metrics:
  * OBTM 41 (r = 1.875), where the corner factor is 0.9992;
  * SSQTM 43/44, where the factor is 0.527 but r = 6.3;
  * SSTM 38 (7.48, with corner classes 4.06);
  * BQTM 38 (3.37, with corner classes 1.401);
  * OBQTM 48, the same as Hoey's 1980s supercube quarter-turn bound;
  * ATM 26.
* For n ≥ 13 only n = 13 SSQTM, 16 BQTM, 16 ATM, 18 and 19 OBTM and 20 SSTM have r < 4. There the corner state is
  almost uniformly distributed at such depths, so no gain is expected (not computed).

## 4. Towards Lean

* **A.** Its margin is 7%, so a much smaller quotient is unlikely.
* **B. A coset space of 2,520 classes suffices, and it is the smallest corner coset space that does.**
  * `scan_f` is EXP_017's `scan.cpp` with the population read from `SCANF`. It was run with F = 24!²/2 over the EXP_017 subgroup
    list in increasing index (`logs/scan_super_btm34.txt`). All 625 entries of index ≤ 2,520 were tested in double precision.
  * The first and only hit is at index **2,520**: the subgroup P50 (|P| = 18, twist subgroup of dimension 4). It is the same type as
    EXP_017's smallest BTM ≥ 30 certificate.
  * **Exact check** (`exact_verify_super.py`: EXP_017's exact verifier with budget 34 and population 24!²/2; it uses
    EXP_015's sticker model; `h2520_P50.txt`; `logs/exact_verify_super_2520.log`):
    * minimum class count **279513449054727924486064683451292447807880624931936**;
    * class population 1458 · 24!²/2 = **280633083806518500889068274569513028445798400000000**;
    * ratio **0.99601033**, 2 classes below their population;
    * this program's total word count, 938863980431024604533150183934932938017044768820415168, equals the CRT total above.
  * The minimality below 2,520 has the same status as in EXP_017. It is double precision and relies on the completeness of
    GAP's subgroup enumeration. The margin of the 2,520 hit is only 0.4%, so a proof must use exact arithmetic.
  * Quotients that the formal library already supports fail. The 5103-class quotient (S₆, as for SSQTM ≥ 38) gives 1.037 at best.
  * **The Fano quotient of the formal SSTM ≥ 33 proof also certifies B.** It has 21,870 classes, H = GL(3,2) with no
    twists, and start x = 0152436:0010212 as in EXP_017 and `formalization/sstm33` (`h21870_fano.txt`,
    `logs/exact_verify_super_fano21870.log`, exact):
    * minimum class count 26823674900014164399100605000254188194288288581696;
    * population 168 · 24!²/2 = 32336322413919827262937908180849237845606400000000;
    * ratio **0.82952151**, with 382 classes below population.
  * So a Lean proof can reuse `FanoCore` and the packed twist operations of the SSTM ≥ 33 patch. It needs only the BTM block
    counts, the budget 34, the new target class, and a supercube version of `lower_bound_anchored` without the colour-fibre
    step (task L1).
  * A Lean proof would also need:
    * a supercube statement, with labelled centres;
    * its fibre count 24!²/2 per corner state, which needs the reachability (parity) theorem for labelled centres and wings;
    * the word recurrence, as in `formalization/sstm33`.

## 5. Literature checked

* Hirata, arXiv:2404.07337 (v7): probabilistic predictions only.
* Demaine et al., ESA 2011: asymptotic Θ(n²/log n).
* arXiv:2112.08602, *n×n×n Rubik's Cubes and God's Number: A Group Theoretical Analysis*: asymptotic counting.
* The Speedsolving wiki (God's Number): no supercube or 5×5×5 SSQTM entries.
* Hoey's Cube-Lovers lower bounds for the 4×4×4: supercube quarter-turn twist metric 48.
* Not readable: Rokicki's forum table (HTTP 503) and the Speedsolving thread 98502 (HTTP 403).
* E. Stanwood, *Lower bounds for God's number of the 4×4×4 cube* (December 2026; local clone of
  `jamf999/rubik-4x4-gods-number-lower-bounds`, `main.tex` l. 181–188 and `refs.bib`).
  * It cites T. Rokicki, "Lower bounds for n x n x n Rubik's Cubes (through n=20) in six metrics", Domain of the Cube
    Forum, 18 July 2011, as the source of the plain counting bounds. The six metrics include the single-slice quarter turns
    ("q-s").
  * It treats only the 4×4×4. Our plain values for n = 4 agree with the ones it quotes from Rokicki's table: 29, 32, 35, 37.
  * So Rokicki's 5×5×5 q-s entry is most likely the plain value 54, which candidate A would improve by one. We could not
    check this, nor whether his odd-n convention counts middle-layer turns.
  * Neither source mentions the supercube.

## Reproduce

```sh
g++ -O3 -march=native -fopenmp cls.cpp -o cls; g++ -O3 -march=native -fopenmp exact.cpp -o exact
g++ -O3 -march=native -fopenmp exact_dump.cpp -o exact_dump; g++ -O2 -march=native bfs5.cpp -o bfs5
python3 gens.py                                         # tables vs BFS, n = 3, 4, 5
python3 count.py                                        # plain counting table
python3 run_exact.py SSQTM 5 54 1191830,123080,5320     # candidate A, exact (needs sympy)
python3 run_exact.py BTM 4 34 313880,39366,123080 'f(7)*3**6*f(24)**2//2'   # candidate B
python3 indep.py 4 BTM 34 2147483647; python3 indep.py 5 SSQTM 54 2147483647; python3 indep.py 5 SSQTM 54 2147483629
python3 cmp_all.py                                      # all class counts, both programs
./bfs5 5 SSQTM 4; ./bfs5 4 BTM 3
```
