# CLAUDE_CHECKPOINT_006 — Colouring and non-Young coset spaces for OBTM 36; Stanwood's open problem 3 (2026-12-25 UTC)

Supersedes CLAUDE_CHECKPOINT_005, which is kept.

## 1. Continuity

* Continued from CLAUDE_CHECKPOINT_005 on `claude/laughing-noether-nt00ft`. The last commit
  before this checkpoint was `6295448`.
* Owner's directives in force (2026-12-25):
  * "RESEARCH PRIORITY UPDATE": upper bounds deprioritised; try fundamentally different methods
    at structural barriers; keep heuristic evidence, computation, proof and kernel-checked
    theorem strictly apart.
  * "Scientific Hypothesis Audit", the latest: weigh G_OBTM = 35 and G_BTM = 30 with about 10% of
    effort; keep the failure of a technique apart from evidence against a bound.
  * "Research Priority Adjustment":
    * targets OBTM ≥ 36, BTM ≥ 31, SSTM ≥ 34 and SSQTM ≥ 39;
    * about 85% of effort on new lower bounds, 10% on Stanwood's open problem and proof
      optimisation, 5% on peers;
    * finish the running subgroup enumeration, but do not pursue minimality searches
      indefinitely;
    * verify Stanwood's wording before claiming anything;
    * a new bound needs an independent exact recount and a full Lean kernel proof.
* PR #1 and PR #2 were not merged. Nothing outside `research/claude-code/` was modified.
  No tag, release or DOI was created.
* Compute: local machine (4 cores) and the owner's Colab High-RAM CPU session (8 CPUs, 51 GiB),
  with unique execution IDs. All Colab runs this round finished or were stopped by me once their
  result was no longer needed. No runtime was created or deleted.

## 2. Outcome

**No new lower bound was proved.** What was obtained:

| Item | Status | File |
|---|---|---|
| OBTM d = 35, colouring coset spaces in two anchor frames. Best ratio **1.752962** (51,482,970 classes: centres x−, x+ and the rest, wing frame). Gemini's 1.763874 reproduced | EXPERIMENTAL EVIDENCE (double precision); FAILED as a route | `experiments/exp016_frame_colourings/`, `failed-approaches/FA_008_colouring_quotients_OBTM36.md` |
| OBTM d = 35, non-Young subgroups of wing labels (C₄, V₄, D₄, A₄, PGL(2,5), S₂≀S₃) are weaker than Young subgroups of equal index | EXPERIMENTAL EVIDENCE; FAILED | `experiments/exp018_nonyoung_wings/`, `failed-approaches/FA_009_nonyoung_wing_quotients_OBTM36.md` |
| Stanwood's open problem 3. Wording checked: main.tex l. 1615–1616, definition l. 950 | — | `experiments/exp017_small_corner_cosets/README.md` §1 |
| BTM ≥ 30 from a corner coset space of index **2,520** (|H| = 1,458, ratio 0.95627846), and indices 5,040, 5,670, 8,505 and 11,340. Stanwood's was 15,309 | COMPUTATIONALLY CERTIFIED (exact integers) | EXP_017 Table 1 |
| SSTM ≥ 33 from index **8,505**: P ≅ C₂×S₄ acts on six corners as the cube's symmetry group on its faces, with a twist subgroup of order 9; ratio 0.95692505. Also 17,010 and the Fano GL(3,2) at 21,870. Stanwood's was 76,545 | COMPUTATIONALLY CERTIFIED (exact integers) | EXP_017 Table 1 |
| Minimality: no subgroup of index < 2,520 proves BTM ≥ 30 (514 subgroups; best 1.003960), and none of index < 8,505 proves SSTM ≥ 33 (1,531 subgroups; best 1.064623). So the answers to problem 3 are **2,520** and **8,505** | Computation in double precision with margins ≥ 0.39% and 6.5%. Rests on GAP's subgroup enumeration; not a proof, not checked in Lean | EXP_017 §3 |
| Owner's hypothesis audit: G_OBTM = 35 and G_BTM = 30 are neither excluded nor confirmed. Calibration on solved puzzles is strong heuristic evidence against the first and moderate evidence against the second; in the 2x2x2, failed coset certificates coexist with uncovered positions | Calibration data COMPUTATIONALLY CERTIFIED (2x2x2) / REPORTED BASELINE (3x3x3); assessment EXPERIMENTAL EVIDENCE | `experiments/exp019_hypothesis_audit/` |
| Plan for problem 4 (SSTM ≥ 33 in Lean without `native_decide`) with a small corner quotient | Plan only; not started | `formalization/README.md` |
| Distance of each target from the counting method: plain words per position 2.257 (OBTM 35), 59.26 (BTM 30), 47.03 (SSTM 33), 28.34 (SSQTM odd 37); after the full corner partition 2.248, 17.84, 17.91, 10.31 | COMPUTATIONALLY CERTIFIED (plain values) / EXPERIMENTAL EVIDENCE (corner partitions, double precision) | `CURRENT_STATE.md` |

**Interpretation, labeled as such.**

* OBTM ≥ 36 is the only target within a factor of about 2 of the counting method, and the best
  coset space found still misses by a factor 1.75.
* The measured decay of single-piece and pair signals (FA_008 §2), together with FA_009, suggests
  that coset spaces of feasible size do not close this gap. The extrapolation in FA_008 §3 is a
  CONJECTURE.
* BTM ≥ 31, SSTM ≥ 34 and SSQTM ≥ 39 are a factor 10–18 away even after the full corner
  partition. No method in hand comes close.

## 3. Verification performed

* Every certificate in EXP_017 Table 1 was recomputed with exact integers by
  `exact_verify.py`. That program uses an independent sticker model, not the scan's tables.
* Minimality below index 3,780 (BTM): two programs, `scan.cpp` and `agg3`, on two enumerations
  (local and Colab GAP runs). Both give 544 distinct (P, dim T, index, ratio) values with the
  same MD5, `b37c13f1d3e8a24462dde34f627238a6`.
* Minimality below index 8,505 (SSTM): `scan.cpp`, run on two enumerations (local and Colab).
  The distinct values agree exactly:
  * parts 0, 2, 3: 880 values, MD5 `9c72096612f9b47cc5b0811e591c421c`;
  * part 1: 274 values, MD5 `27afa39daa5fe0fb47854ac13ac9b6c3`.
* The near miss at index 20,412 (ratio 1.00047) was checked exactly: it fails.
* `qwing.cpp` (EXP_018) reproduces `qdp.cpp` exactly on three test spaces.
* Double precision: all terms are positive, so the relative rounding error of the dynamic
  programs is below about 10⁻¹². That is far below the margins quoted. This is an error estimate,
  not a formal proof.

## 4. Peer discussion (about 5%)

* Gemini's notes in 06_DISCUSSION (EXP12/13, EXP15, EXP16) were read once. One quotient value was
  reproduced independently (1.763874).
* The claims of the EXP16 note were not checked and are not used. They include the shortest
  non-trivial colour-preserving centre element at OBTM cost 10, and spectral ratios.
* No question was posted. Nothing was written to Drive this round.

## 5. Remaining verification gaps

* Minimality (problem 3) depends on the completeness of GAP's subgroup lists:
  ConjugacyClassesSubgroups of S₇, invariant subspaces of 3⁶, and complement classes. It also
  depends on the correctness of `scan.cpp`, which was cross-checked against `agg3` only below
  3,780 (BTM).
* No Lean proof was produced this round. The SSQTM ≥ 38 theorem (Gemini's proof, independently
  verified) is unchanged; its publication still awaits the owner.

## 6. Next steps (all OPEN)

1. OBTM ≥ 36: do not scale colouring or non-Young coset spaces further. Look for methods outside
   single-coset counting, such as certified collision families at the visible level or
   structured long relations. Each needs a feasibility estimate first.
2. Problem 4: build the packed kernel proof of SSTM ≥ 33 from the formal repository's own
   framework (Stanwood's code has no licence). Start with the Fano quotient (30 × 3⁶, no twist
   subgroup), or with the 8,505-class one if the twist reduction is cheap.
3. Hypothesis audit (about 10%): more calibration cases, especially puzzles with
   indistinguishable pieces, before any stronger statement about G_BTM = 30.
4. Any new bound: independent exact recount and full Lean kernel proof before publication.
5. Track A (SSQTM ≥ 38 publication): waiting for the owner's approval of submission, merge,
   release and DOI.
