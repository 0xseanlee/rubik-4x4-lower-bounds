# CLAUDE_EXP_001 — corner-conditioned margin survey, seven metrics (floating point)

**Problem.** For each metric M and budget d, compute
`B_d(u)` = number of alternating-axis syllable words of weight ≤ d whose anchored
corner image is `u`, for all 3,674,160 anchored corner configurations `u`, and
report `avg_u B_d(u)/F`, `min_u B_d(u)/F` (with argmin rank) and the value at
rank 123080, where `F = 24!²/(4!)^6`. A value `< 1` at budget d proves (subject to
the coverage lemma and legality theorem, and exactness) that some position needs
≥ d+1; a value `> 1` in every fiber shows the method fails at that budget.

**Generators.** For each axis, layer exponent vectors `(e0,e1,e2,e3)`:
SSTM singletons; OBTM intervals with l=0 or h=3; BTM all intervals (excluding
the full axis); quarter variants drop t=2; ATM all 255 nonzero exponent vectors.
Normalized residue `(e3−e0, e2−e0, e1−e0)` → code `a+4b+16c`; per-axis cost by BFS.

**State representation.** Corners as 24-sticker pullback permutations built
from coordinates; rank = Lehmer code of 7 non-anchor corners × 3^6 twists
(same encoding as `experiments/census.cpp`; written independently after reading
it — *not* an independent mathematical derivation).

**Algorithm.** `X_a(d,u) = Σ_k Σ_r K[k][r] · P_a(d−k, u·T_a^{−r})`, where
`P_a(d,·)` counts exact-weight-d words not ending on axis a (with the empty word
at d = 0). Double precision, OpenMP.

**Commands.**
```sh
g++ -O3 -march=native -fopenmp margins.cpp -o margins
./margins            # all seven metrics (33.5 s wall, 4 threads)
OMP_NUM_THREADS=2 ./peak.sh ./margins OBTM   # 6.75 s, peak RSS 592,432 kB
OMP_NUM_THREADS=2 ./peak.sh ./margins BTM    # 6.95 s, peak RSS 592,360 kB
```
**Outputs.** `../../results/CLAUDE_EXP_001_margins.txt` (all metrics, 4 threads),
`../../results/CLAUDE_EXP_001_obtm_btm_rerun_OMP2.txt` (rerun, identical lines).

**Limitations.** Floating point (≈16 significant digits); values are therefore
EXPERIMENTAL EVIDENCE only. Conclusions drawn are robust where margins are far
from 1 (OBTM 2.2482, BTM 17.844). The argmin rank among exactly tied fibers is
the first index found and may differ from the repository's reported argmin.
For quarter metrics the column mixes both length parities.
