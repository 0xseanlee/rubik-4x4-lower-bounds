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

---

# Session 2 (2026-12-24, continued from CLAUDE_CHECKPOINT_002)

Branch `claude/laughing-noether-nt00ft`, fast-forwarded to the checkpoint commit
`a83cadb5fcedc1addb6d60f7f44037a54914f0c4`. Same container class: 4 vCPU,
15 GiB RAM, g++ 13.3.0, Python 3.13.18. Peak RSS was sampled with
`exp001_margins/peak.sh`. Every number below was copied from the program outputs
in `results/`.

## CLAUDE_EXP_007 — exact corner × wing-sign census (also the exact OBTM table, ex-EXP_008)

* Source `experiments/exp007_wing_sign_exact/wingsign_exact.cpp`. It is an
  unsigned 192-bit DP over (corner configuration, wing sign), 7,348,320 states,
  written separately from `census.cpp` and `margins.cpp` (README there).
* Outputs:
  * `results/CLAUDE_EXP_007_OBTM_d33-36.txt` (2 min 11 s wall, 4 threads, ~3.2 GB);
  * `results/CLAUDE_EXP_007_BTM_d29-31.txt` (1 min 33 s).
* Built-in checks passed at every depth:
  * the global sum equals the closed-form `A_d`;
  * all 3,674,160 corner configurations are reached;
  * the anchor is fixed.
* Validation against the repository: BTM 29 target fiber, minimum fiber
  (835556408429374189280933103305520939928), deficient-fiber count (1650984) and
  global total are identical to `experiments/results/census.txt`.
* Status:
  * COMPUTATIONALLY CERTIFIED (exact integers, one implementation). It is also
    consistent with the float EXP_001 to every printed digit.
  * The repository's BTM 29 integers are INDEPENDENTLY REPRODUCED. The
    reproduction is separately written code in this branch using the same
    mathematical reduction; its author had read `census.cpp`.

Exact ratios (values ÷ F, or ÷ N = 3,674,160·F for global counts):

| Metric | d | global words ≤ d / N | min fiber B(u)/F | min half-fiber B(u,s)/(F/2) | smallest minority share |
|---|---:|---:|---:|---:|---:|
| OBTM | 34 | **0.10887886** | 0.10831649 | — | 0.500000000 |
| OBTM | 35 | 2.25711425 | **2.24820399** | **2.24820399** | 0.500000000 |
| OBTM | 36 | 46.79112871 | 46.65015720 | — | 0.500000000 |
| BTM | 29 | 1.54911819 | **0.41479344** | — | 0.500000000 |
| BTM | 30 | 59.25537994 | **17.84381166** | **17.84381166** | 0.500000000 |
| BTM | 31 | — | 759.31005436 | — | 0.500000000 |

* OBTM 34 global, exactly: words ≤ 34 = 805833872313470991564376490258261198847636160,
  N − words = 6595362969251430878309717484240313137152363840 > 0. This is an exact
  re-derivation of the counting step of Rokicki's OBTM ≥ 35. Two codes agree:
  the C++ fiber sum and the Python big-integer recurrence.
* **Wing-sign refinement (OP-3): FAILED for both metrics.** The split is balanced
  to ≥ 9 digits in every fiber (FA_003).
* All floating-point gap figures of CLAUDE_EXP_001 are now confirmed exactly
  (2.2482 → 2.24820399; 17.844 → 17.84381166).

## CLAUDE_EXP_004 — exact labeled-group ball (OBTM w ≤ 6, BTM w ≤ 5) + sampling of the next weight

* Source `experiments/exp004_labeled_ball/ball.cpp` and the independent checker
  `verify_sticker.py` (README there).
* Runs:
  * OBTM W = 6: 75 s, peak RSS 10.2 GB;
  * BTM W = 5: 74 s, 10.5 GB;
  * sampling runs: 330 s and 321 s, about 5.6 GB.
* Keys are exact 3×64-bit. The piece-consistency assertion held on 1.1·10⁸
  (OBTM) and 1.2·10⁸ (BTM) states.

| OBTM w | A_w (words) | g_w (labeled group shell) | vis_w (visible shell) | minimal reducible | g_w/g_{w−1} | g_w/A_w |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 27 | 27 | 27 | 0 | — | 1 |
| 2 | 567 | 567 | 567 | 0 | 21.000000 | 1 |
| 3 | 11,745 | 11,742 | 11,742 | 3 | 20.708995 | 0.999745 |
| 4 | 243,486 | 243,152 | 243,152 | 226 | 20.707886 | 0.998628 |
| 5 | 5,047,596 | 5,027,471 | 5,026,667 | 9,305 | 20.676248 | 0.996013 |
| 6 | 104,639,202 | 103,859,254 | 103,810,159 | 157,943 | 20.658350 | 0.992546 |
| 7 (sampled) | 2,169,224,064 | 2.145050·10⁹ ± 9.8·10⁴ | — | 1.63·10⁶ ± 0.04·10⁶ | 20.65343 ± 0.00095 | — |

| BTM w | A_w | g_w | vis_w | minimal reducible | g_w/g_{w−1} | g_w/A_w |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 54 | 54 | 54 | 0 | — | 1 |
| 2 | 2,073 | 2,070 | 2,070 | 3 | 38.333333 | 0.998553 |
| 3 | 79,278 | 78,832 | 78,649 | 231 | 38.083092 | 0.994374 |
| 4 | 3,032,502 | 2,991,581 | 2,973,289 | 13,446 | 37.948815 | 0.986506 |
| 5 | 115,996,272 | 113,130,559 | 111,963,451 | 486,860 | 37.816312 | 0.975295 |
| 6 (sampled) | 4,436,978,076 | 4.273738·10⁹ ± 3.5·10⁵ | — | 9.78·10⁶ ± 0.15·10⁶ | 37.77704 ± 0.00307 | — |

* **Model check.** vis_w equals Norskog's published positions column through
  depth 4 for OBTM (27, 567, 11742, 243152), BTM (54, 2070, 78649, 2973289) and
  SSTM (36, 999, 27186, 738096; `results/CLAUDE_EXP_004_SSTM_W4_modelcheck.txt`).
  Norskog's values are REPORTED BASELINE.
* **Independent reproduction.** The Python checker recomputes g_w and vis_w for
  OBTM w ≤ 4 and BTM w ≤ 4, with identical values
  (`results/CLAUDE_EXP_004_python_checks.txt`).
* **New data (single C++ implementation, exact).** OBTM vis₅ = 5,026,667,
  vis₆ = 103,810,159; BTM vis₅ = 111,963,451; and the labeled-group shells above.
  The visible values have not been compared with an external depth-5/6 table.
* **Sampling.** M = 2·10⁶, seed 20261224, exact reducibility test per sample.
  It was validated at w = 5 from the W = 4 ball: estimate 5,027,709 ± 587 vs
  exact 5,027,471. Status: EXPERIMENTAL EVIDENCE (statistical).
* Observations:
  * OBTM: all visible coincidences through weight 4 are labeled-group relations
    (g₄ = vis₄).
  * The group shell deficit relative to 20.730510 is −0.11%, −0.26%, −0.35%,
    −0.37% at w = 4..7. It is levelling off.
  * BTM: −0.79%, −1.14%, −1.24% at w = 4..6.

## CLAUDE_EXP_005 — minimal reducible words and certificates

* Lists come from the same runs:
  * `certificates/CLAUDE_CERT_001_OBTM_minred_w6.txt.gz`, 167,477 lines;
  * `certificates/CLAUDE_CERT_002_BTM_minred_w5.txt.gz`, 500,540 lines.
  * SHA-256 values are in `certificates/README.md`.
  * Two runs (with and without visible tracking) produced byte-identical files.
* All 667,017 lines were verified by `verify_sticker.py`: alternation,
  `y' ≺ y`, and equality of the 96-facelet labeled states. Runtimes: 5.6 s and
  14.8 s. The same script also machine-checks Lemma 2 of CLAUDE_PROOF_001 for all
  3·64·64 same-axis syllable pairs.
* BTM weight 2 has exactly 3 minimal reducible words. They are the
  middle-block half-turn commutations of CLAUDE_CONJ_001, which is now certified
  (PROOF_LEDGER).
* Status: COMPUTATIONALLY CERTIFIED. Each relation is checked by two independent
  implementations. Completeness of the lists rests on the C++ enumeration.

## CLAUDE_EXP_006 — growth of the R-free (relation-pruned) language

* Source `experiments/exp006_pruned_growth/pruned.cpp`: an Aho–Corasick automaton
  with a weight DP. Each run takes ≤ 5 s.
* Outputs: `results/CLAUDE_EXP_006_{OBTM_R4,OBTM_R5,OBTM_R6,BTM_R4,BTM_R5}.txt`.
* Exact checks: T_d = g_d for every d ≤ W, all OK. All T_d are exact integers
  (two base-2¹⁰⁰ limbs; OBTM to d = 40, BTM to d = 36). An earlier run in this
  session used long double at large d; the exact values replaced it.
* Independent check `pruned_check.py` (Python big integers, different automaton):
  all five totals (OBTM ≤ 35 for W = 4, 5, 6; BTM ≤ 30 for W = 4, 5) are identical
  (`results/CLAUDE_EXP_006_python_check.txt`). It shares the relation files and the
  covering lemma with `pruned.cpp`.

| Metric | W | automaton states | growth rate | reduction | R-free words ≤ D / N |
|---|---:|---:|---:|---:|---:|
| OBTM | 4 | 616 | 20.7135576 | 0.082% | D=35: 2.1978 |
| OBTM | 5 | 16,294 | 20.6880143 | 0.205% | D=35: 2.1143 |
| OBTM | 6 | 238,927 | 20.6673216 | 0.305% | D=35: **2.0509** |
| BTM | 4 | 19,671 | 37.9780830 | 0.714% | D=30: 48.535; D=29: 1.2779 |
| BTM | 5 | 649,686 | 37.8618720 | 1.017% | D=30: **44.769**; D=29: 1.1824 |

* Required: OBTM growth ≤ 20.254 (−2.30%); BTM ≤ 34.748 (−9.16%) in the best
  corner fiber.
* Exact totals of R-free words:
  * OBTM ≤ 35, W = 6: 15179313467925327614012000463996613897695392602;
  * BTM ≤ 30, W = 5: 331343928446124040810254837980209728819462053922.
* Status: the counts are COMPUTATIONALLY CERTIFIED (exact); the growth rates are
  long double. Verdict FAILED: the global count is 2.05·N (OBTM) and 44.8·N (BTM).
  The pruned count in the best BTM fiber was not computed. See FA_004 and FA_005.
