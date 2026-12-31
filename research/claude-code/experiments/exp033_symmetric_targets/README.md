# EXP_033 — test of route R1 (order-3 symmetric targets) and orbit of the outer cuts

2026-12-31. **No new bound.** Statement and reading: `failed-approaches/CLAUDE_FA_017_symmetric_contact_free_targets.md`. OBTM, canonical words of cost ≤ 35, DBL corner fixed. Local runs only.

| program | what it does | result | label |
|---|---|---|---|
| `src/symfam.cpp` | exact numbers of J-words for the 162 σ-fixed elements of the 2×2×2 block group J; all products with the pons asinorum Y; which are contact-free | Y·b 47, a·Y 11, Y·a·Y 29, a·Y·b 1,340 with both parts nontrivial (`results/symfam.txt`, position lists in `results/*_positions.txt*`) | COMPUTATIONALLY CERTIFIED |
| `src/axis.cpp` | relative density of the words on a pattern "colour axis at each centre place" (9,465,511,770 patterns), unbiased meet in the middle | home 185,151 ± 208 (exact value of the second session: 184,932); the two refuting positions 0.833 ± 0.004 (five independent runs; the exact value of the second session is 0.841100) (`results/axis_three_part.txt` for all 409 patterns, `axis_two_part.txt`, `axis_borderline.txt`) | EXPERIMENTAL EVIDENCE |
| `src/axis_summary.py` | table over the 409 patterns | — | — |
| `src/verify_pos.py` | rebuilds the two refuting positions from cubie coordinates, independent of the C++ program | σ-fixed, contact-free, same colouring (`results/verify_pos.txt`) | COMPUTATIONALLY CERTIFIED |
| `src/orbit.py` | order of the group of the outer cuts (depths 1 and 3) on corners × wings | 3,604,333,606,207,488,000 = \|3×3×3 group\|/12 (`results/orbit.txt`); corrects one row of BARRIER_005 | COMPUTATIONALLY CERTIFIED (sympy) |
| `src/inv_selfsym.py` | positions invariant under the central inversion (order 2): their number, and the words that are their own mirror image | \|T\| = 1.4435·10²⁴; 1.522·10²⁵ such words of cost ≤ 35, growth 5.2325 (`results/inversion.txt`) | COMPUTATIONALLY CERTIFIED (exact integers) |
| `src/inv_pairdens.py` | pair-level density of the words on T; control on uniform positions | 1.620 ± 0.011 on T (control 1.006 ± 0.007); needed < 0.977. **FAILED** as a target, see FA_011 §6 | EXPERIMENTAL EVIDENCE |
| `src/inv_check.py` | checks of the two programs above: corner chirality, brute force to cost 4, parity classes | passed; density 1.59–1.62 in all four parity classes | — |

A position line holds: shape, index of the first J-part, index of the second J-part (−1: absent), number of words, colours of the 96 facelets (face order x−, x+, y−, y+, z−, z+; colour = 2·axis + side).

Usage: `g++ -O3 -march=native -fopenmp -o symfam src/symfam.cpp && ./symfam` (10 s, writes `cand.txt`); `./axis 110 77 60 < results/refuting_positions.txt` (1 min, 2 GB); `python3 src/verify_pos.py results/refuting_positions.txt`; `python3 src/orbit.py`. `python3 src/inv_selfsym.py`; `python3 src/inv_pairdens.py energy_D35.bin 1 4000` and `python3 src/inv_check.py energy_D35.bin` (seconds; the table `energy_D35.bin` is written by `exp022_cold_set_statistics/energy.py` and is in the scratch archive of the Drive backups).
