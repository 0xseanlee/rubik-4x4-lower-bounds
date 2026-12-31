# EXP_032 — control of the high-order terms for OBTM ≥ 36 (Discord seminar round 2)

2026-12-28/31. **No new bound. OBTM ≥ 36 stays OPEN.** Statements and proofs: `proofs/CLAUDE_PROOF_006…`, `proofs/CLAUDE_BARRIER_007…`, `failed-approaches/CLAUDE_FA_016…`.
OBTM, canonical words of cost ≤ 35 unless noted, DBL corner fixed. All programs ran locally (4 cores); no Colab. Data files `perms.bin`, `energy_D35.bin` come from EXP_027/EXP_022; C++ programs start in the folder that
holds them (`p7/` in the scratch archive of the Drive backup). Large binaries are not committed.

## 1. Remainder bounds (2026-12-29/30)

| program | what it does | result | label |
|---|---|---|---|
| `sign_cert.py` | exact rational box check and constant for the uniform sign rule | T₃₅ ≥ −2.4·10⁻¹⁵ in every unitary representation | THEOREM (computer-assisted) |
| `sign_smallD.py`, `signrule.py` | smallest eigenvalues on small spaces | all above −ε_D; ≈ −10⁻¹⁶ (rounding) at D = 35 | COMPUTATIONALLY CERTIFIED (double precision) |
| `sign_lp.py`, `toy_sign.py` | value of the sign rule in certificates | no gain on six two-piece clusters; toy gas 0.4577 → 0.4370 at order 4 | EXPERIMENTAL EVIDENCE |
| `ident.py` | decoupling identity, three one-piece clusters | identity error 1.8·10⁻¹⁵ | COMPUTATIONALLY CERTIFIED (double precision) |
| `star_check.py` | averaged cumulant inequality, 11,592 states | holds; gap 10⁻⁵–10⁻³ | same |
| `split.cpp` | corrected split bound against the true remainder, 4–5 pieces | table in BARRIER_007 §3 | same |
| `lab5.cpp`, `lab5x.cpp`, `cross.py`, `var.py`, `grid.py` | exact five-piece densities, correlations between clusters, gains of tilts | ρ ≈ 0.016–0.022; FA_016 | same |
| `fixpt.cpp` | mean return density over all starts, cost 34 | BARRIER_007 §6 | EXPERIMENTAL EVIDENCE |
| `chkB.py` | recomputation of session B's audit of CP024 (its points 1–3) | agrees | INDEPENDENTLY REPRODUCED |
| `blocknorm.py` | elementary lower limit of ‖T₃₅‖ on functions of more than k pieces (orbit of the solved cube under the outer cuts) | 2.16·10⁻⁷ (k ≤ 6), 2.12·10⁻⁷ (k = 7) | THEOREM (elementary, double precision) |

`lab5x.cpp` adds labelled centre slots (`x:<slot>`). Its printed number of placements counts them like corners and is wrong; `cross.py` renormalises. Labelled centre slots are a diagnostic only. They never enter a certificate.
`signrule2.py` (Lanczos on three-piece spaces) did not converge, because the spectrum crowds at 0; no value is reported from it.

## 2. Never-cut contacts (2026-12-28/29)

| program | what it does | result | label |
|---|---|---|---|
| `prL.cpp` | 10⁷ random words: pruned share, all-cut share, by the length statistic L | pruned 0.90707; all 108 contacts cut 0.43061; all-cut share of the pruned words 0.43499 (`results/prL_10M.txt`) | EXPERIMENTAL EVIDENCE |
| `nevercut2.cpp` | distribution of the number of never-cut contacts | P(0) = 0.43069 ± 0.00015; then 0.3052, 0.1522, 0.0643, 0.0265 (`results/nc20.txt`) | EXPERIMENTAL EVIDENCE |
| `cfmitm.cpp`, `cfm.py` | density of the words on contact-free positions, meet in the middle | 1.214 ± 0.019 on all of them, 1.046 ± 0.032 for L ≤ −1.1 (`results/cfm.txt`); needed < 1.1229 | EXPERIMENTAL EVIDENCE |
| `lp0.py`, `lp1.py` | linear-programming bounds for P(0) from S₁…S₅ | degree 2–5: 0.5925, 0.5874, 0.5165, 0.5083 | arithmetic on sampled S_i |
| `alive.cpp` | exact DP over the set of contacts still uncut (36 contacts) | distinct sets modulo symmetry at cost 1…8: 2, 10, 87, 1147, 17756, 267598, 3548395, 30146507: infeasible | FAILED (size) |
| `axis3.cpp`, `ac.cpp`, `bf5.cpp`, `nevercut.cpp` | earlier variants and brute-force checks | `results/axis3.txt` | — |

## 3. How cold are larger wing–corner sets? (2026-12-28)

`cold3.cpp`, `cold3b.cpp`: annealing on the product of exact one-, two- and three-piece terms. **Model values, not exact ratios.**
3W 0.867, 4W+1K 0.781, 5W+2K 0.728, 7W+4K 0.624, 8W+4K 0.583, 10W+5K 0.516, 12W+6K 0.458, 18W+6K 0.327; with 7 corners: 9W 0.537, 11W 0.475, 12W 0.447, 24W 0.243.
Checks: `chk4.py`, `mitms.cpp` (meet-in-the-middle sampling) reproduce exact 4- and 5-piece values (0.8258 ± 0.0001, 0.7881 ± 0.0001); 9 pieces 0.677 ± 0.011 against the model 0.664; 11 pieces 0.61 ± 0.07 against 0.624.
`tri.cpp` tabulates the three-piece terms (249 MB, not committed); `sector.cpp`, `subcold*.cpp` give the pair-model minima by piece type: W 0.6073, C 0.4293, WK 0.2532, WC 0.1446, WCK 0.0657 (C, WC, WCK with labelled centre slots: diagnostic only).

## 4. Dependence beyond low orders (2026-12-31)

Statements: PROOF_006 §4–§4.2 (Theorem 7 and its limit), FA_016 (updates of 2026-12-31). C++ programs start in `p7/`; the density tables come from `lab5.cpp`/`lab6.cpp`.

| program | what it does | result | label |
|---|---|---|---|
| `lab6.cpp` | exact six-piece densities at D = 35 (24⁶ entries, 8.4 GB, about 50 s) | agrees with the five-piece program to 2.5·10⁻⁷ | COMPUTATIONALLY CERTIFIED (double precision) |
| `corr66.py`, `rest.py`, `rest_ww.py` | norms of the dependence form 𝔇 between two groups of pieces, on all functions, beyond 1-piece and beyond 2-piece functions | 3W\|3W: 0.0139 → 0.0056 → 0.00075; 2W1K\|2W1K: 0.0137 → 0.0023 → 0.00012; 4W\|2K: 0.0196 → 0.00007 → 0.000003 (`corr66.txt`, `rest*.txt`) | same |
| `cold66.py` | the same norm on functions supported on the coldest 90/50/10 % of the first group; tilts r^(−β) | 3W\|3W beyond 2 pieces: 0.00012 / 0.00009 / 0.00007 (`cold66.txt`) | same |
| `grow.py` | the same norms between 2–4 wings and two corners (or two labelled centre slots, diagnostic only), when the wing group grows | 2, 3, 4 wings against 2 corners, beyond one-piece functions: 0.000045, 0.000054, 0.000068 (`grow.txt`) | same |
| `halves.cpp`, `halves.py` | random words: probability that given edge pairs of wings stay paired; correlation of these events for two halves of the wings, 2\|2 to 12\|12 | 0.0091, 0.0043, 0.0041, 0.014, 0.074, **0.27** (0.20–0.31 over 462 splits) (`halves.txt`, 2.6·10⁸ words) | EXPERIMENTAL EVIDENCE |
| `six.cpp`, `grid6.py` | six real disjoint five-piece clusters (30 of the 31 wings and corners): allowed Hölder loss; product weights tested on 4·10⁷ random words | s ≤ 0.0055 (all words), 0.0075 (pruned words); sampled ratio 0.8565, 0.7849, 0.7088, 0.656, 0.616 at β = 4, 8, 16, 24, 32 against the product 0.8542, 0.7816, 0.7087, 0.661, 0.617 (`six_40M.txt`, `grid6.txt`) | EXPERIMENTAL EVIDENCE (sampling); allowed loss: exact arithmetic on the tables |

**Reading.** Small groups are almost independent once functions of one and two pieces are treated exactly. Large groups are not, in the sense of the L² norm: words of outer-layer turns only keep all edge pairs together, and this rare event (2.7·10⁻⁷) is shared by both halves. A usable bound must
exclude such positions (weights that vanish there) or treat such words separately.

## Usage

`g++ -O3 -march=native -fopenmp -o split src/split.cpp`; then from the data folder `split 35 17 2 w:0 w:6 w:7 k:1 k:2` (depth, cut, exact order, pieces). Five pieces: about 5 minutes. `lab6 OUT 35 w:0 w:6 w:7 k:1 k:2 w:3` writes a 764 MB table; run one instance at a time (8.4 GB). Every other check needs less than two minutes.
