# EXPERIMENT_LOG — Claude branch

All runs: container described in ENVIRONMENT.md, g++ 13.3.0, Python 3.13.18.
Outputs are copied verbatim into `results/`. Nothing here was fabricated or
edited after the run.

---

## CLAUDE_EXP_001 — corner-conditioned margin survey (7 metrics, floating point)

* Record: `experiments/exp001_margins/README.md`; source `experiments/exp001_margins/margins.cpp`
  (SHA-256 `7f4cea9d83460f3e2c0c38f8e36da479d912c7a3a654b3ca59d356a6753ee0e1`).
* Output: `results/CLAUDE_EXP_001_margins.txt`
  (SHA-256 `c683753828681c32e70dd86cad7881738342edeb53a1a80d5f280c3dd8d01f48`);
  rerun of OBTM and BTM with 2 threads: `results/CLAUDE_EXP_001_obtm_btm_rerun_OMP2.txt` (identical lines).
* Runtime: all seven metrics 33.5 s wall / 101 s user (4 threads). OBTM alone 6.75 s,
  BTM alone 6.95 s (2 threads); peak RSS ≈ 592 MB each (sampled VmHWM).
* Status: EXPERIMENTAL EVIDENCE (double precision).

Key numbers (ratio = words of weight ≤ d ending in a fiber / F):

| Metric | d | average over fibers | minimum over fibers (rank) | rank 123080 |
|---|---:|---:|---:|---:|
| OBTM | 34 | 0.10888 | 0.10832 (39366) | 0.10853 |
| OBTM | **35** | 2.2571 | **2.2482** (192456) | 2.2517 |
| OBTM | 36 | 46.791 | 46.65 (1458) | 46.705 |
| BTM | 29 | 1.5491 | 0.41479 (627623) | 0.50019 |
| BTM | **30** | 59.255 | **17.844** (3225314) | 21.217 |
| BTM | 31 | 2266.6 | 759.31 (1453345) | 891.3 |

Interpretation:
1. OBTM: average ratio < 1 at 34 reproduces Rokicki's OBTM ≥ 35. At 35 **every**
   corner fiber has ≥ 2.2482·F words, so corner-conditioned counting with
   alternating syllable words **cannot** prove OBTM ≥ 36. The fibers are nearly
   uniform (min/avg = 0.9961) because every cost-1 OBTM residue moves the corners
   (`K[1][0] = 0`).
2. BTM: the rank-123080 value 0.50019 and the minimum 0.41479 agree with the
   repository's exact integers (`1007574467656414230685562627103782860668/F`,
   `835556408429374189280933103305520939928/F`). For BTM ≥ 31, every fiber has
   ≥ 17.844·F words at budget 30: a 17.8× gap.
3. Other metrics (out of current scope) are in the output file; they agree with
   the repository's SSTM 33 target value (0.69841) and show no corner-only
   improvement for ATM (22), BQTM (33) or OBQTM (41 with parity).

---

## CLAUDE_EXP_002 — exact rerun of the repository verifier (SSTM 33, BTM 30)

* Record: `experiments/exp002_baseline_rerun/README.md`.
* Command: `sh experiments/verify.sh` from the repository root.
* Output: `results/CLAUDE_EXP_002_baseline_verify.log`: byte-identical
  `census.txt`, `meet.txt`, `extra.txt`; compare.py lines
  `BTM budget 29 rank 123080 1007574467656414230685562627103782860668 shortfall 1006817078047883314841603847545817139332`
  and the SSTM analogue; exit 0; wall 2m37.1s.
* Status: REPORTED BASELINE, re-executed. The project's own code ran in a fresh
  environment, confirming determinism and the recorded integers. It is not an
  independent reproduction or derivation (relabelled in rev. 2,
  CLAUDE_AUDIT_002 E3).

---

## CLAUDE_EXP_003 — exact-weight word counts vs reported shells

* Source `experiments/exp003_shallow_redundancy/redundancy.py`; output
  `results/CLAUDE_EXP_003_shallow_redundancy.txt`. Runtime < 1 s. Exact integers.
* OBTM: words 1, 27, 567, 11745, 243486, 5047596, 104639202 (d = 0..6);
  reported positions through 4: 1, 27, 567, 11742, 243152. Visible redundancy
  0.026% (d=3), 0.137% (d=4). Asymptotic canonical growth A₄₀/A₃₉ = 20.7305.
* BTM: words 1, 54, 2073, 79278, 3032502, 115996272, 4436978076;
  positions 1, 54, 2070, 78649, 2973289. Visible redundancy 0.145% (d=2),
  0.793% (d=3), 1.953% (d=4). Asymptotic growth 38.2510.
* Positions are REPORTED BASELINE (Norskog 2011; BTM depth 4 also in
  `audit/shallow_audit.log`). These are **visible** coincidences, an upper bound
  on what interior relation pruning can use (CLAUDE_PROOF_001, remark 1).
* Derived requirement (corrected in rev. 2, CLAUDE_AUDIT_002 E2): OBTM ≥ 36 needs
  the effective growth rate to fall by the factor 2.2571^(1/35) = 1.02353, i.e.
  by 2.30% (20.7305 → ≤ 20.254) on average over 35 (global count; 2.29% for the
  best fiber). BTM ≥ 31 needs the factor 17.844^(1/30) = 1.10082, i.e. a 9.16%
  reduction (38.2510 → ≤ 34.748) in the best fiber. (Rev. 1 wrote “2.35%” and
  “10.1%”, which are the factors minus one.)
  Observed one-step shell ratios at d = 4: OBTM 20.708 (positions) vs 20.731
  (words), −0.11%; BTM 37.805 vs 38.252, −1.17%.
