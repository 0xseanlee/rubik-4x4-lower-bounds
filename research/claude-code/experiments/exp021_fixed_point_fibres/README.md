# EXP_021 — σ-fixed corner fibres: census, rigorous spike bounds, low-frequency projections, 2×2×2 calibration

The analysis and labels are in `../../proofs/CLAUDE_BARRIER_004_repair_b_fixed_fibres.md`. These are experiments
E2 and E3 from the seminar with Gemini (2026-12-25), plus E4/E5.

| File | What it does | Run | Output |
|---|---|---|---|
| `e2.cpp` | Lang-map meet-in-the-middle census of σ-fixed OBTM positions of distance ≤ 2·MAXC, per σ-fixed corner fibre | `g++ -O3 -march=native -std=c++17 -fopenmp e2.cpp -o e2 && ./e2 6` (4 min, 5.2 GB) | `output/e2_w{4,5,6}.txt`, `output/e2_positions_w6.txt` (1247 positions: corner key, wing words, centre-colour word, distance), `output/e2_w6.err` |
| `spikes.py` | Rigorous lower bound on each fibre's word mass N_35(T_q) from the census | `python3 -I spikes.py output/e2_w6.txt` | `output/spikes_w{5,6}.txt` |
| `e4.cpp` | Exact canonical-word DP at D = 35 on the corner space, the centre 2-colouring space C(24,12) and wing spaces of 4 σ-orbits; T_q-averages of the class ratios | `g++ -O3 -march=native -std=c++17 e4.cpp -o e4 && ./e4 35 8 1` (≈ 10 min, 3 GB) | `output/e4_D35.txt` |
| `e5.cpp` | The same for one labelled wing σ-orbit (12,144 states), all 8 orbits | `g++ -O3 -march=native -std=c++17 e5.cpp -o e5 && ./e5 35 0` (< 1 s) | `output/e5_D35_labelled1.txt` |
| `e5.cpp` (pair mode) | One labelled orbit plus one unlabelled orbit (16.2M states, 7.4 GB) | `./e5 35 3 1` (10 min, 7.4 GB) | `output/e5_D35_pair.txt` (orbit 1 labelled with orbit 0, 2, 3 unlabelled: 1.01534, 1.00766, 1.00840) |
| `cube2.py` | 2×2×2 (DBL fixed): full BFS, HTM/QTM canonical-word DP, Fix(σ) and the reflection-fixed sets, Burnside check | `python3 -I cube2.py` | `output/cube2.out` |

## Main numbers

* **E2.** σ-fixed positions at distance 0, 4, 5, …, 12: 1, 2, 2, 1, 1, 22, 64, 183, 118, 853.
  * Internal checks: hash-only matches 0; U-side counts = A_m; the radius-5 census agrees between two
    deduplication codes.
* **Fibre bounds.**
  * Mass ≥ 3|T_q| (Repair B refuted) for the 5 fibres with d_cor ≤ 7.
  * For the 92 fibres with d_cor ≥ 10 (earlier text: 98; all refuted since, PROOF_004): 0.011–0.141 of 3|T_q|.
* **E4/E5: T_q-averages of the class ratio.**
  * Corners: 0.998–1.003 for d_cor ≥ 10.
  * Centres: 1.13904.
  * Wings, 4 unlabelled orbits: 0.9888–1.0019.
  * One labelled wing orbit: 1.0031–1.0090, mean 1.0043.
* **2×2×2 QTM.** Σ_{Fix∖e} N_10 = 456 < 483 = 3·161, so σ-Burnside certifies distance ≥ 11 where counting
  certifies only 10. The true diameter is 14.

## Model

* `e2.cpp`, `e4.cpp` and `e5.cpp` use the sticker model of EXP_004, unchanged:
  * `buildStickers`, `layerTurn`;
  * anchored DBL frame, so layer 0 never turns;
  * the 27 block moves {3}, {2,3}, {1,2,3} × 3 axes × 3 angles.
* σ is (x,y,z) ↦ (z,x,y) on stickers. `e2.cpp` checks that σ(Q[a][j]) = Q[a+1][j] for every layer turn.
* Canonical words:
  * e2 uses syllables (t1,t2,t3) with cost [t1≠0]+[t2≠t1]+[t3≠t2];
  * e4/e5 use an automaton on (last axis, last block) that orders the blocks inside a syllable.
* e2 reproduces A_m for m ≤ 6 exactly. The e4/e5 DP totals match |L≤35| to at least 9 digits.
