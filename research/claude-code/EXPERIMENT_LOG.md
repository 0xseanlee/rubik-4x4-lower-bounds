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

# Session 3 (2026-12-24, after the owner directive: OBTM ≥ 36 about 70%, BTM ≥ 31 about 30%)

Continues from `892912b` (CLAUDE_CHECKPOINT_003).

## CLAUDE_EXP_009 — shells of weight W+1 and W+2 by exact-test sampling

* Source: `experiments/exp009_shells_colour/ballx.cpp`. The README gives the
  completeness proofs of the exact tests (Lemmas A and B).
* Outputs: `results/CLAUDE_EXP_009_010_OBTM_W6.txt` and `..._BTM_W5.txt`.
* **Validation.** Twelve estimated quantities were compared with exact EXP_004
  values (BTM from W = 3, OBTM from W = 4). All deviations are ≤ 2.1σ, with no
  consistent sign (table in the README).
* **Regression.** The relation file written by the OBTM W = 6 run is byte-identical
  to CERT_001 (SHA-256 `3dea4c5c…f0a6`).

| metric, w | g_w (estimate) | g_w/g_{w−1} | minred_w/λ^w | (g−vis)/g | samples |
|---|---:|---:|---:|---:|---:|
| OBTM 7 | 2.145130·10⁹ ± 1.4·10⁵ | 20.65420 ± 0.00133 | 0.0932% ± 0.0035% | 8.4·10⁻⁴ | 10⁶ |
| OBTM 8 | 4.429922·10¹⁰ ± 2.9·10⁶ | 20.6511 ± 0.0019 | 0.0466% ± 0.0018% | 1.06·10⁻³ | 2·10⁶ (1.5·10⁵ visible) |
| BTM 6 | 4.273495·10⁹ ± 4.9·10⁵ | 37.77490 ± 0.00435 | 0.305% ± 0.006% | 1.42·10⁻² | 10⁶ |
| BTM 7 | 1.613586·10¹¹ ± 3.0·10⁷ | 37.758 ± 0.008 | 0.149% ± 0.005% | 1.77·10⁻² | 8·10⁵ (5·10⁴ visible) |

* These agree with the session-2 estimates (OBTM g₇, BTM g₆) within 0.5σ.
* The OBTM relation density halves from weight to weight: 0.243%, 0.199%, 0.093%,
  0.047% at w = 5–8.
* The shell ratio is almost stationary: 20.6584, 20.6542, 20.6511.
* Extrapolations from g₈ (constant ratio; geometric deceleration; linear decline
  of −0.0031 per weight) give |B_G(35)| ≈ 2.005·N, 1.988·N and 1.895·N.
  CLAUDE_CONJ_003 is strengthened.
* BTM: relation densities 0.595%, 0.305%, 0.149% at w = 5–7, again halving; shell
  ratios 37.8163, 37.7749, 37.758.
* Extrapolating with a constant ratio, or with geometric deceleration (differences
  ×0.41), gives |B_G(30)| ≈ 41.8·N or 41.5·N.
* Under uniform fibers that is ≈ 12.5·F in the best corner fiber. EXP_011 shows that
  hard fibers are pruned less, so the real value is higher. CLAUDE_CONJ_004 is
  strengthened.
* Runtimes: OBTM 75 s build, 108 s phase A, 566 s phase B, 12 GB. BTM: about 2 min
  build, 187 s EXP_010, 299 s phase A, 830 s phase B, 12.6 GB.
* Status: EXPERIMENTAL EVIDENCE (sampling with exact per-sample tests; each table hit
  is verified by replay).

## CLAUDE_EXP_010 — centre-colour relation potential

* Same program, exact census over all least words of weight ≤ W (OBTM W = 6,
  BTM W = 5).
* Solved-colouring check: the number of `y` with a colour-equal earlier partner
  equals `g_w − vis_w` of EXP_004 exactly for every w (OBTM: 804 and 49,095; BTM:
  183, 18,292 and 1,167,108).
* OBTM W = 6: 1.43 million classes at weight 6, largest class 19.
* BTM W = 5: 15.2 million classes and 2.27·10⁹ pairs at weight 5, largest class
  2,038.

The random-context density is `Σ_y min(1, Σ_z P_mono)/λ^w`:

| | w=2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|
| OBTM, all pairs | 0 | 0 | 8.4·10⁻⁷ | 4.4·10⁻⁶ | 1.03·10⁻⁵ |
| OBTM, first and last syllable differ | 0 | 0 | 8.4·10⁻⁷ | 3.1·10⁻⁶ | 4.3·10⁻⁶ |
| BTM, all pairs | 2.1·10⁻⁵ | 8.8·10⁻⁵ | 2.1·10⁻⁴ | 3.9·10⁻⁴ | — |
| BTM, first and last syllable differ | 2.1·10⁻⁵ | 6.8·10⁻⁵ | 7.7·10⁻⁵ | 1.2·10⁻⁴ | — |

* Needed: about 4% (OBTM 36) and 18% (BTM 31).
* Dominant separating permutations at BTM weight 5 are 9², 7², 5²3², 11², …; a
  4-per-colour colouring is never constant on those.
* Status: COMPUTATIONALLY CERTIFIED (exact enumeration; the densities are sums of
  exact rationals, printed in long double). Verdict FAILED (FA_006).

## CLAUDE_EXP_011 — per-fiber uniformity of relation pruning (BTM)

* Source: `experiments/exp011_fiber_pruning/fiberprune.cpp`. The DP runs over the
  product of the R-free automaton (BTM, relations of weight ≤ 4) and a corner
  quotient.
* Checks:
  * well-definedness of the quotient action on 800,000 random pairs;
  * `T_d = g_d` for d ≤ 4;
  * the global ratio at D = 30 equals EXP_006's exact 0.819087.

| quotient | D | global pruned/unpruned | hardest fiber ÷ global | easiest 1% ÷ global |
|---|---|---|---|---|
| ORI (729) | 30 | 0.819087 | 1.0142 | 0.9476 |
| PERM (5040) | 30 | 0.819087 | 1.0153 | 0.9732 |

* Relation pruning is weaker in hard corner fibers. FA_005's uniform estimate
  (≈ 13·F in the best full corner fiber) is therefore optimistic.
* Status: EXPERIMENTAL EVIDENCE (double precision).

## Peer discussion

* Posted `Q_CLAUDE_001_coset_coincidence_certificates_2026-12-24` in Drive
  06_DISCUSSION. It asks Astra and Gemini NEON for any rigorous technique that bounds
  the number of `H`-cosets meeting a ball. Research continues without waiting.
* The folder was otherwise empty when checked at 16:30 and 17:07 UTC.

# Round 4 (session 4, 2026-12-25)

Machine: 4 cores, 15 GB RAM. Several jobs shared the CPU, so the wall times are
inflated.

## Audit runs of EXP_009 (CLAUDE_AUDIT_003)

* Source: `experiments/exp009_shells_colour/ballx.cpp`, patched:
  * new `AUDIT` mode;
  * word-length guard fixed to `Wt ≤ 6`;
  * `isLeast` and `isVisLeast` now report the code path.
* Regression in normal mode, `BTM 3 3 … 20000 20000 5000 7`: output identical to the
  session-3 binary apart from timings; minred file byte-identical.
* `OBTM 3 3 au_o3 0 300000 0 11 AUDIT` (8 min):
  * weight 4: all 243,432 candidates, 0 mismatches;
  * weight 5: 300,000 of 5,037,876 candidates, 0 mismatches.
* `BTM 2 2 au_b2 0 200000 0 11 AUDIT`:
  * weight 3: all 79,170 candidates, 0 mismatches;
  * weight 4: 200,000 of 3,017,088 candidates, 0 mismatches (5 min).
* An exhaustive OBTM weight-5 audit was started and stopped after about 40 CPU-minutes
  (estimated 3 CPU-hours). Its weight-4 part, identical to the above, is kept.
* Status: COMPUTATIONALLY CERTIFIED for these radii. This is not independent
  reproduction, because it is the same code.

## CLAUDE_EXP_012 — exact toy collision testbed

* Source: `experiments/exp012_collision_toy/toy.cpp`. The labeled level is
  corner permutation × 4 labeled centres of colour 1 (1,285,320,960 states). The
  coloured level is unordered, with 53,555,040 states.
* `toy OBTM 1`: 12.3 min wall time. `toy BTM 1`: 15.5 min.
  * Both report 600,000 action checks OK, and every labeled state is reached.
  * Labeled/coloured eccentricities: OBTM 10/9, BTM 9/8.
* `analyze_toy.py` gives exact dispersion and the exact LP on the exact moments.
* Headline numbers:
  * OBTM D = 7, μ = 3.36: 14.6% uncovered, against 3.5% for Poisson and 6.2% for the
    per-fiber independent model;
  * OBTM D = 8: 448 uncovered, against 1.8 for Poisson;
  * BTM D = 7, μ = 13.7: 1.58% uncovered, against 1.1·10⁻⁶ for Poisson;
  * Var/Mean up to 2.27 (OBTM) and 7.00 (BTM);
  * the first LP order that certifies is 5, 17 and 10 respectively.
* Status: COMPUTATIONALLY CERTIFIED (toy); EXPERIMENTAL EVIDENCE for the cube.

## CLAUDE_EXP_013 — exact LP for moment certificates

* `moment_lp.py`, `partner_requirement.py`. They use an exact rational simplex and run
  in under 1 minute.
* A first attempt with scipy's floating-point LP gave values violating a valid
  Bonferroni bound at r ≥ 7. It was discarded and replaced.
* Results: CLAUDE_PROOF_003 §5.
* Status: COMPUTATIONALLY CERTIFIED for the heuristic Poisson inputs.

## CLAUDE_EXP_014 — exact quotient (pattern-database) eccentricities

* `quot.cpp`. Its modes are CORNER, CENTRE k and WING k. Outputs:
  `results/CLAUDE_EXP_014_quotients.txt`.
* A first draft asserted a false wing reference-facelet invariant; the program
  detected the failure, and the check was replaced by the correct position-action check.
* Timings: OBTM CENTRE 2 took 5.9 min, and WING 6 took 3.6 min.
* Results:

  | | corners | 1 colour | 2 colours | 3 wings | 4 wings | 5 wings | 6 wings |
  |---|---|---|---|---|---|---|---|
  | OBTM | 11 | 6 | 10 | 7 | 8 | 9 | 10 |
  | BTM | 11 | 5 | 8 | 7 | 7 | 8 | 9 |

* The corner distribution equals the 2×2×2 half-turn distribution.
* Status: COMPUTATIONALLY CERTIFIED.

## CLAUDE_EXP_015 — the 5103-class corner quotient in other metrics

* Files: `experiments/exp015_quotient5103/` (programs and `output.txt`). About 17 s.
* Exact integers. The smallest words/population ratio is 1.24117 for SSTM 33, 1.00952 for BTM 30 and
  2.25569 for OBTM 36, so none is certified. SSQTM 38 has 0.95869. See
  `verification/CLAUDE_AUDIT_004_ssqtm38_lean.md`.

## CLAUDE_EXP_016 — colouring coset spaces in the corner and wing frames (OBTM 36)

* Files: `experiments/exp016_frame_colourings/`. Local runs (seconds to minutes) and Colab High-RAM
  CPU runs: four of about 13 minutes and two of about 70 minutes with 4 threads.
* Double precision. The best ratio is **1.752962**: 51,482,970 classes (centres x−, x+ and the
  other 16 as three colours, wing frame). Gemini's 1.763874 was reproduced. Nothing certifies.
  FA_008.

## CLAUDE_EXP_017 — small corner coset spaces (Stanwood's open problem 3)

* Files: `experiments/exp017_small_corner_cosets/`. GAP enumeration in parts (local and Colab).
  The scans ran on both machines: `scan.cpp`, plus `agg.cpp` as a cross-check.
* Exact certificates (independent sticker model):
  * BTM ≥ 30 with index 2,520 (ratio 0.95627846), 5,040, 5,670, 8,505 and 11,340;
  * SSTM ≥ 33 with index 8,505 and 17,010 (ratio 0.95692505), and with index 21,870 from the
    Fano GL(3,2) (ratio 0.94499544).
* Minimality, double precision: nothing below 2,520 certifies BTM ≥ 30, the best being 1.003960.
  Nothing below 8,505 certifies SSTM ≥ 33, the best being 1.064623.
  The near miss for SSTM, index 20,412 with ratio 1.00047253, was confirmed with exact integers.

## CLAUDE_EXP_018 — non-Young wing coset spaces (OBTM 36)

* Files: `experiments/exp018_nonyoung_wings/`. Local, one core, seconds to minutes per run.
* At equal size, Young subgroups beat C₄, V₄, D₄, A₄, PGL(2,5) and S₂≀S₃. FA_009.

## CLAUDE_EXP_019 — audit of the rival hypotheses G_OBTM = 35, G_BTM = 30

* Files: `experiments/exp019_hypothesis_audit/`. Local, under a minute.
* 2x2x2 (exact): the distance distributions match the published ones (HTM 11, QTM 14). Coset
  certificates at d = G − 1 fail by a factor of 20–90 although positions are uncovered.
* Canonical words per position at the known diameters: 178, 570, 1,098 and 6.2·10⁵. The
  hypotheses would need 2.26 (OBTM 35) and 59.3 (BTM 30).
* 4x4x4 BTM d = 30, best class: corner places 46.1, one centre colour 58.1 (double precision).

## CLAUDE_EXP_020 — joint pruning × quotient; H_C distances (Gemini EXP20A check)

* Files: `experiments/exp020_context_collisions/`, `results/CLAUDE_EXP_020_*.txt`. Colab High-RAM
  CPU: two labeled balls (≈ 110 s each), `ctxvis` (75 s OBTM, 423 s BTM), `jointprune` WP = 5 (167 s).
  Local: `jointprune` WP = 3 and 4.
* Joint pruning × one centre colour (OBTM, D = 35): the gains multiply to within 0.12% (weight ≤ 5:
  1.975715 against 1.973287). The heuristic "≈ 1.59" for the best colouring quotient is therefore
  realistic, and it is > 1. Nothing certifies.
* H_C distances: Gemini's OBTM result (none ≤ 9, 30 at cost 10) and BTM minimum distance 5 are
  reproduced. Gemini's BTM numbers 3, 18, 30, 109 are cumulative; per cost they are 3, 15, 12, 79.
* Random-context visible collisions (cross-check of EXP_010): about 5·10⁻⁶ per unit of weight
  (OBTM), which is negligible.

## CLAUDE_EXP_021 – CLAUDE_EXP_027
* Documented in their folders under `experiments/` and in CURRENT_STATE (not repeated here).

## CLAUDE_EXP_028 — corner classes for n×n×n cubes and the 4×4×4 supercube
* Files: `experiments/exp028_nxn_corner_class_bounds/`. Exact CRT program, independent modular program, sticker BFS, EXP_017 scan
  and exact verifier with the supercube population.
* Candidates: 5×5×5 SSQTM ≥ 55 (coldest class 0.929946 at D = 54); supercube BTM ≥ 35 (0.579711; 2,520-class certificate 0.99601033).

## CLAUDE_EXP_029 — SSQTM 39 with short-factor exclusions
* Files: `experiments/exp029_ssqtm39_factor_obstruction/`. Unsafe words of cost ≤ 6 by hashing 55.9 million words on 72 labelled points;
  R − J per corner class at odd D ≤ 37.
* GPT's 5103-class values reproduced; full corner state floor 9.317477. FAILED as a route to 39.

## CLAUDE_EXP_030 — BTM ≥ 31: joint counts of corners, wings and same-coloured centres
* Files: `experiments/exp030_btm31_joint_counts/`. Corner DP and backward word sampler (`c31.h`), corner × wing DP (`cw`),
  conditional pair tables (`ctab`, `ctab2`), replica exchange (`pt`, `pt2`).
* Corner × one wing: minimum 16.8535 words per position at budget 30 (all wings). Two wings ≈ 0.90 and centre colours ≈ 1 inside the
  coldest corner class; smooth joint weights ≈ 0.40 at KL 15 nats. FAILED as a route to 31 (FA_015).

## CLAUDE_EXP_031 — BTM ≥ 31: union of all path classes at one wing endpoint
* Files: `experiments/exp031_fixed_wing_endpoint_union/`. Exact number of path classes per corner state (CRT, brute-force check at budgets ≤ 4), class sizes by sampling, collision and agreement tests
  over wing endpoints.
* At least 3.98657793 path classes per colouring over every corner state. Counting cannot show a gap (BARRIER_006).
## CLAUDE_EXP_032 — OBTM ≥ 36: control of the high-order terms
* Files: `experiments/exp032_remainder_control/`. Exact five-piece densities, corrected split bound against the true remainder, certified constant of the uniform sign rule, correlations between clusters, never-cut contacts (sampling).
* No certificate. Results in PROOF_006, BARRIER_007, FA_016.
* 2026-12-31: exact six-piece densities, norms of the dependence beyond low orders, six real disjoint clusters, sampled correlation between large halves of the wings (README §4).

## CLAUDE_EXP_033 — OBTM ≥ 36: symmetric, contact-free targets (test of session B's route R1)
* Files: `experiments/exp033_symmetric_targets/`. Exact word counts of the 2×2×2 block group, products with the pons asinorum, centre-axis densities by meet in the middle, exact orbit of the outer cuts.
* The proposed target is refuted by two explicit positions with at least 300,390,686,209,386 words each (FA_017). One row of BARRIER_005 corrected.
