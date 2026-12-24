# CLAUDE_EXP_007 — exact corner × wing-sign census (OBTM 33–36, BTM 28–31)

**Question (OP-3, CLAUDE_PROOF_002).** Is there an anchored corner configuration
`u` and wing sign `s` with `B_d(u,s) < F/2` at OBTM d = 35 or BTM d = 30? The
experiment also turns the floating-point gap figures of CLAUDE_EXP_001 into exact
integers, as the owner asked (all floating-point gap figures are preliminary
until checked exactly).

## Method

`wingsign_exact.cpp` (C++17, OpenMP, unsigned 192-bit integers, no floating
point in any count). It was written separately from `experiments/census.cpp` and
from `exp001_margins/margins.cpp`:

* corner configurations are 24-sticker pullback permutations from an explicit
  rotation, numbered in BFS discovery order by a hash map, with no rank formula;
* the residue table is rebuilt from layer-interval exponent vectors and split by
  corner power `a` and wing sign `(b+c) mod 2`. The sign law is CLAUDE_PROOF_002;
  `exp004_labeled_ball/ball.cpp` checks it on labeled wing permutations for all
  189 syllables;
* the DP is `X_a(d,(u,s)) = Σ_{k,r,σ} K[k][r][σ] · P_a(d−k, (T_a^{−r}u, s−σ))`
  with full-width base-2⁶⁴ limbs and unsigned __int128 accumulation. Overflow
  aborts.

The program checks itself at every depth:

* the sum over all states of exact-weight counts equals the closed-form `A_d`;
* the cumulative sum equals `Σ A_d`;
* all 3,674,160 corner configurations are reached;
* the anchor never moves.

The repository's target fiber (PROOFS.md §4 table) is located by its physical
description, not by rank.

## Validation against the repository (BTM, d = 29)

| Quantity | This program | Repository (`experiments/results/census.txt`) |
|---|---|---|
| target fiber B₂₉ | 1007574467656414230685562627103782860668 | same |
| min over fibers B₂₉ | 835556408429374189280933103305520939928 | same |
| deficient fibers at 29 | 1650984 | same |
| global words ≤ 29 | 11465328645874141502839693579536637209947015872 | same (`total`) |

## Commands

```sh
g++ -O3 -march=native -fopenmp -std=c++17 wingsign_exact.cpp -o wse
./wse OBTM 33 36    # 2 min 11 s wall (4 threads), ~3.2 GB
./wse BTM 29 31     # 1 min 33 s wall
./wse BTM 28 29     # validation run, 1 min 40 s
```

## Outputs

`../../results/CLAUDE_EXP_007_OBTM_d33-36.txt`,
`../../results/CLAUDE_EXP_007_BTM_d29-31.txt`. See EXPERIMENT_LOG.md.
