# CLAUDE_EXP_019 — Audit of the rival hypotheses G_OBTM = 35 and G_BTM = 30

Status:
* The 2x2x2 numbers are exact: BFS and exact word counts. Both distance distributions match the
  published ones. COMPUTATIONALLY CERTIFIED.
* The 3x3x3 word counts are exact. The 3x3x3 distance data are a REPORTED BASELINE (§2).
* The comparison with the 4x4x4 is a heuristic, i.e. EXPERIMENTAL EVIDENCE. It proves nothing in
  either direction.

Owner's request (2026-12-25, "Scientific Hypothesis Audit"):
* do not assume OBTM ≥ 36 or BTM ≥ 31;
* weigh God's number exactly 35 (OBTM) and exactly 30 (BTM);
* keep the failure of a proof technique apart from evidence that a bound is false.

## 1. What is known rigorously

* OBTM: G ≥ 35 (in Rokicki's table of counting bounds; Lean proof by Stanwood). BTM: G ≥ 30 (first announced by Lee on
  17 December 2026; first complete Lean proof by Stanwood). BTM ≥ 30 was re-certified in EXP_017. (Attribution corrected 2026-12-28.)
* No proof excludes G_OBTM = 35 or G_BTM = 30. No proof confirms them either. A confirmation
  needs an upper bound: every position solvable within 35 or 30 moves (§4).
* The failure of every lower-bound route tried (FA_001–FA_009) is a fact about those methods. It
  is not evidence that the bounds are false. §3 shows that, in a puzzle whose diameter is known,
  the same kind of certificate fails by a large factor although far positions exist.

## 2. Calibration on puzzles with a known diameter

W_d is the number of canonical words of cost ≤ d (alternating axes, one syllable per axis), and
N is the number of positions.

| Puzzle, metric (diameter G) | d | W_d / N | Positions beyond d |
|---|---:|---:|---:|
| 2x2x2 HTM (G = 11) | 9 | 4.94 | 17.05% |
| | 10 | 29.6 | 0.072% (2,644) |
| | 11 | 177.7 | 0 |
| 2x2x2 QTM (G = 14) | 11 | 6.47 | 23.8% |
| | 12 | 28.8 | 2.46% |
| | 13 | 128.2 | 0.0075% (276) |
| | 14 | 570.2 | 0 |
| 3x3x3 HTM (G = 20) | 18 | 6.16 | (not used) |
| | 19 | 82.3 | about 4.9·10⁸ positions, about 1.1·10⁻¹¹ (reported estimate) |
| | 20 | 1,098 | 0 |
| 3x3x3 QTM (G = 26) | 25 | 6.7·10⁴ | > 0 |
| | 26 | 6.2·10⁵ | 0 |
| **4x4x4 OBTM, if G were 35** | 35 | **2.257** | 0 would be needed |
| **4x4x4 BTM, if G were 30** | 30 | **59.26** | 0 would be needed |

Notes on the table:

* 2x2x2: `c22.cpp`, `output_c22.txt`. This is the anchored corner state of the 4x4x4, with
  3,674,160 positions. The distance distributions are those published for the 2x2x2: HTM ends
  with 623,800 and 2,644 positions, QTM ends with 90,280 and 276.
* 3x3x3: `words333.py`, `output_333.txt`.
  * The diameters 20 (HTM) and 26 (QTM) are published results (cube20.org).
  * The count of about 4.9·10⁸ positions at distance 20 is an estimate. cube20.org gives
    estimates for distances ≥ 16; the value was confirmed only through a secondary source in a
    web search and was not re-fetched.
* 4x4x4: exact integers from EXP_002 and EXP_007. W₃₄/N = 0.108879 (OBTM) and W₂₉/N = 1.549118
  (BTM) follow from the same syllable costs.

**Gap between the plain counting bound and the diameter.**

| Case | Counting bound | Diameter | Gap |
|---|---:|---:|---:|
| 2x2x2 HTM | 9 | 11 | 2 |
| 2x2x2 QTM | 10 | 14 | 4 |
| 3x3x3 HTM | 18 | 20 | 2 |
| 3x3x3 QTM | 21 | 26 | 5 |
| 4x4x4 OBTM, if G = 35 | 35 (W₃₄/N = 0.1089) | 35 | 0 |
| 4x4x4 BTM, if G = 30 | 29 (W₂₉/N = 1.55); 30 with the corner quotient | 30 | 1 |

## 3. Coset averages versus coverage (2x2x2, exact)

`c22b.cpp`, `output_c22b.txt`: per-position word counts, and the best class of two coset spaces.

| Metric | d | Uncovered positions | Best class, twists (729 classes) | Best class, permutation (5,040 classes) | Minimum per position |
|---|---:|---:|---:|---:|---:|
| HTM | 10 = G − 1 | 2,644 | 22.8 words per position | 23.6 | 0 |
| HTM | 11 = G | 0 | 149.7 | 154.0 | 16 |
| QTM | 13 = G − 1 | 276 | 91.5 | 44.3 | 0 |
| QTM | 14 = G | 0 | 441.3 | 201.7 | 24 |

* A coset certificate can fail by a factor of 20 to 90 at d = G − 1 although uncovered
  positions exist. So **a failed quotient certificate is no evidence of complete coverage.**
* For comparison, the 4x4x4 values are:
  * OBTM d = 35: the best class has 1.753 words per position (51,482,970 classes, EXP_016).
  * BTM d = 30, best class per coset space (`output_btm30.txt`):

    | Coset space | Classes | Words per position in the best class |
    |---|---:|---:|
    | full corner state | 3,674,160 | 17.84 (exact, EXP_007) |
    | corner places only | 40,320 | 46.1 |
    | one centre colour | 10,626 | 58.1 |

## 4. What a confirmation would need, and hard-state search

* **Upper bound.** For a puzzle of this kind, the diameter has been determined only by
  exhaustive coset solving, for the 3x3x3 with 4.3·10¹⁹ positions. The 4x4x4 has
  N = 7.4·10⁴⁵, 1.7·10²⁶ times more. No constructive method is known to come anywhere near 35 or
  30 moves. We have not verified any published 4x4x4 upper bound in these metrics, so none is
  quoted here.
* **Hard-state search.** A search proof that one explicit position needs ≥ 36 OBTM moves (or ≥ 31
  BTM) costs at least 5.5·10³¹ (or 1.7·10³⁰) nodes with the best heuristics available (FA_007).
  Symmetric candidates, analogues of the superflip, can be named, but their distance cannot be
  decided with current means. Not attempted.
* **Coverage.** The actual coverage of the 4x4x4 at depth 35 or 30 cannot be measured: optimal
  solving of a random 4x4x4 position at these depths is infeasible.

## 5. Assessment

Each statement is labelled.

* **Rigorous.** Neither hypothesis is excluded or confirmed.
* **G_OBTM = 35 (EXPERIMENTAL EVIDENCE against it, strong).** Full coverage would have to happen
  at 2.26 canonical words per position. In every calibration case, a depth with 4.9–6.5 words per
  position still left 17–24% of the positions uncovered, and full coverage came only at ≥ 178.
  The random-coset model (CONJ_005) gives about 13% beyond 35, and the exact toys of EXP_012 show
  more uncovered positions than that model.
* **G_BTM = 30 (EXPERIMENTAL EVIDENCE against it, moderate).** 59.3 words per position lies in the
  range (28.8–128) where the calibration puzzles still had small but positive uncovered fractions
  (2.5% to 7.5·10⁻⁵). The 3x3x3 still had about 10⁻¹¹ uncovered at 82. Even a fraction of 10⁻³⁰
  of the 4x4x4 would be 7·10¹⁵ positions beyond 30. So BTM ≥ 31 is likely, but the margin is
  much thinner than for OBTM.
* **Limitations.**
  * Only four calibration cases, all much smaller than the 4x4x4.
  * None has indistinguishable pieces. The 4x4x4 centres raise the redundancy of words, in the
    direction of better coverage.
  * The numbers of moves per axis differ.
  * Canonical words remove different amounts of redundancy in different puzzles.

  This is a comparison, not a statistical model, and it can be wrong.

Run time: under a minute in total (local).
