# EXP_033 — test of route R1 (order-3 symmetric targets) and orbit of the outer cuts

2026-12-31. **No new bound.** Statement and reading: `failed-approaches/CLAUDE_FA_017_symmetric_contact_free_targets.md`. OBTM, canonical words of cost ≤ 35, DBL corner fixed. Local runs only.

| program | what it does | result | label |
|---|---|---|---|
| `src/symfam.cpp` | exact numbers of J-words for the 162 σ-fixed elements of the 2×2×2 block group J; all products with the pons asinorum Y; which are contact-free | Y·b 47, a·Y 11, Y·a·Y 29, a·Y·b 1,340 with both parts nontrivial (`results/symfam.txt`, position lists in `results/*_positions.txt*`) | COMPUTATIONALLY CERTIFIED |
| `src/axis.cpp` | relative density of the words on a pattern "colour axis at each centre place" (9,465,511,770 patterns), unbiased meet in the middle | home 185,151 ± 208 (exact value of the second session: 184,932); the two refuting positions 0.833 ± 0.004 (five independent runs; the exact value of the second session is 0.841100) (`results/axis_three_part.txt` for all 409 patterns, `axis_two_part.txt`, `axis_borderline.txt`) | EXPERIMENTAL EVIDENCE |
| `src/axis_summary.py` | table over the 409 patterns | — | — |
| `src/verify_pos.py` | rebuilds the two refuting positions from cubie coordinates, independent of the C++ program | σ-fixed, contact-free, same colouring (`results/verify_pos.txt`) | COMPUTATIONALLY CERTIFIED |
| `src/orbit.py` | order of the group of the outer cuts (depths 1 and 3) on corners × wings | 3,604,333,606,207,488,000 = \|3×3×3 group\|/12 (`results/orbit.txt`); corrects one row of BARRIER_005 | COMPUTATIONALLY CERTIFIED (sympy) |

A position line holds: shape, index of the first J-part, index of the second J-part (−1: absent), number of words, colours of the 96 facelets (face order x−, x+, y−, y+, z−, z+; colour = 2·axis + side).

Usage: `g++ -O3 -march=native -fopenmp -o symfam src/symfam.cpp && ./symfam` (10 s, writes `cand.txt`); `./axis 110 77 60 < results/refuting_positions.txt` (1 min, 2 GB); `python3 src/verify_pos.py results/refuting_positions.txt`; `python3 src/orbit.py`.
