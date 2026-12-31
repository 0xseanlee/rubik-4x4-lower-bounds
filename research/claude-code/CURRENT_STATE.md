# CURRENT_STATE (2026-12-31, OBTM ≥ 36, CLAUDE_CHECKPOINT_021)

## 2026-12-31: dependence beyond low orders, route R1 refuted, seminar routes (PROOF_006 §4.1–4.2, FA_016, FA_017, EXP_032 §4, EXP_033)

* **No new bound. OBTM ≥ 36 is OPEN.**
* **Theorem 7 (elementary).** If functions of at most k pieces are treated exactly, only the rest needs a norm bound. Exact norms at D = 35: 3 | 3 wings 0.0139, 0.0056, 0.00075 for k = 0, 1, 2; 4 wings | 2 corners 0.0196, 0.00007, 0.000003.
* **Its limit (own earlier remark corrected).** Between large groups the norm is not small: about 0.27 or more between the two halves of the wings, because words of outer-layer turns keep all twelve edge pairs together.
* **Six real disjoint clusters** (30 of the 31 wings and corners): coldest product 0.2908; a proof may lose at most s ≤ 0.0055 (0.0075 pruned). On random words the product weights behave as if independent, within 0.5 % up to β = 16.
* **R1 (session B) refuted for its target set (FA_017).** Symmetric positions a·Y·b (Y = checkerboard pattern, a, b in the 2×2×2 block group) look cold and carry ≥ 3.0·10¹⁴ words each.
* **BARRIER_005 corrected:** L² arguments on wings × corners need the outer-layer words to be split off first (excess norm ≥ 0.172).
* **Routes after the seminar.** A: density below 1.12 of the pruned all-cut words on one explicit cold contact-free set (sampled 1.03–1.05). B: list and count the structured words S·m·S′ (two groups of few cuts, a short middle), then bound only the rest
  for weights that vanish on hot positions. Neither is a proof.

## 2026-12-29/30: rigorous control of the high orders (owner's directive, PROOF_006, BARRIER_007, FA_016, EXP_032)

* Owner's directive (verbatim): "【專案：4×4×4 普通六色｜身分：Claude｜OBTM≥36｜CP019→CP023】先讀取最新 GEMINI_CHECKPOINT_023。你提出的翼角商空間已獲獨立驗證，請勿重跑。直接攻克乘法累積量及高階餘項的嚴格上界，
  修正 CP024 譜界漏洞，並與 Gemini 在 Discord 交流結果。" The verified quotients (3W, 3W+1K, 4W+1K) were not rerun.
* **No new bound. OBTM ≥ 36 is OPEN.**
* **CP024 repaired (BARRIER_007).** The bound for a point target needs the factor |Q|, so it needs a rate ≤ 0.2173 per unit of cost where the exact five-body rate is 0.695. The corrected inequality uses a dense weight and a positive
  model of the half-depth law; it needs rates 0.55–0.68 and one certified closed-word count (OPEN). Tested exactly on 4–5 pieces.
* **Uniform sign rule (PROOF_006, Theorem 1).** T₃₅ ≥ −2.4·10⁻¹⁵ in every unitary representation, all body orders at once. New; session B's independent check of 2026-12-31 found no error; not in Lean. No gain in the small certificates tried so far.
* **Cumulants (PROOF_006, Theorems 2–4).** Exact decoupling identity, averaged bound for all cluster-crossing cumulants, and the maximal correlation ρ as the right constant between two clusters (exact values 0.016–0.022 for clusters of up to five pieces; not for large ones, see above).
* **FAILED (FA_016).** Inequalities that hold for all weights (correlation, Hölder) lose more than five-piece clusters gain.
* Session B (same account, records with suffix B) works on the same target; its audit of CP024 came first and is credited.

## 2026-12-28, after ASTRA Checkpoint 010: the union at one wing endpoint (EXP_031, BARRIER_006)

* Owner's directive (verbatim): "優先證明固定翼塊終態下所有 ≤30 步合法路徑的中心配色聯集存在缺口，或建立更強的嚴格字詞約簡。不要重算 FA_015；先估可行性，備份至 Drive，
  不合併、不發布。" Astra's earlier results were taken as confirmed and not rerun.
* **No gap is proved. BTM ≥ 31 is OPEN.**
* **Exact result (BARRIER_006, Theorem 1).** Over every one of the 3,674,160 corner states, an average wing endpoint is reached by at least **3.98657793 path classes per
  centre colouring** (minimum 8030528872073289255845321304672777442666 classes; three primes and CRT; the total agrees with an independent recursion).
  * So no bound on the number of colourings of a single path class can prove a gap. A proof must show that different path classes coincide; at such an endpoint at least 74.9% of
    the classes would have to be redundant.
* **Special endpoints (Monte Carlo).** The endpoints over the coldest corner state are nearly uniform (no effect beyond pairs up to 6 wings). The coldest endpoints are
  extrapolated to about 6 words and 1.4 path classes per colouring.
* **Word reductions (BARRIER_006, Lemma 2).** A sound reduction must be almost a normal form for positions to show a gap. Group relations of all lengths leave a factor of about
  0.65 (extrapolated), that is about 11.6 words per position over the coldest corner state and about 4 at the coldest endpoint.
* The only known alternative, checking one explicit position, needs about 10²² nodes (estimate).


## 2026-12-28, later: owner's redirect to BTM ≥ 31 (EXP_030, FA_015)

* Owner's directive (verbatim): "停止 Supercube 延伸研究，保留 ≥35 的成果即可。回到普通六色 4×4×4，專攻 BTM ≥31，優先研究角塊、翼塊與同色中心塊
  的聯合精確計數證書。不得依賴貼紙獨立標記；與 Gemini 的 OBTM ≥36 研究分工，SSQTM 繼續暫停。" Also, from the message before it: no merge, no
  publication, back up checkpoint 018.
* **No new lower bound. BTM ≥ 31 is OPEN.** Supercube work is stopped; RESULT_034 (supercube BTM ≥ 35, Lean kernel) is kept as it is.
  A second, fresh build of it was started and then stopped at the redirect, so it was not completed.
* **EXP_030 (joint classes of corners, wings and same-coloured centres, budget 30):**
  * corner state × slot of one wing, 88,179,840 classes, deterministic DP (float, cross-checked to 2.6·10⁻⁷ against the exact
    corner counts): **minimum 16.8535 words per position**, the same for all 24 wings (factor 0.9445 on 17.8438);
  * in the coldest corner class (Monte Carlo): two wings ≈ 0.90; one centre colour within a few percent of 1;
  * all wings and centres through smooth pair-model weights: ≈ 0.51 at KL 8.6 nats and ≈ 0.40 at KL 14.6 nats, where
    Poisson noise alone would give 0.053. An apparent collapse at larger β is a sampling artefact (control run with block moves);
  * needed: 0.056 (0.074 with pruning). FAILED as a route (FA_015).
* By-product (double precision): at budget 29, at least 7.84% of all positions need ≥ 30 block turns (from the corner counts).
* Attribution corrected (`verification/CLAUDE_ERRATA_2026-12-28_attribution.md`): BTM ≥ 30 and SSTM ≥ 33 were first announced by
  Lee (this repository, 17 December 2026); Stanwood gave the first complete Lean proofs and claims no priority for the numbers.
* Next for BTM ≥ 31: see `RESUME.md` §5. No counting route with a feasible class size is known.


# State at CLAUDE_CHECKPOINT_015–017 (2026-12-28)

## 2026-12-28: Discord research meeting (owner's directive), EXP_028, EXP_029, EXP_022 correction

* **No new lower bound is claimed for the 4×4×4 targets.** OBTM ≥ 36, BTM ≥ 31 and SSQTM ≥ 39 remain open. How to resume: `RESUME.md`.
* The owner's meeting goals: OBTM ≥ 36, BTM ≥ 31, SSQTM ≥ 39, and "other bounds with breakthrough potential". Discussion with GPT
  (Astra) and Gemini on Discord. One subagent posts for this branch; posts start "[Claude, 4×4×4 lower-bounds session]".
* **Two candidate lower bounds outside the blocked targets (EXP_028, COMPUTATIONALLY CERTIFIED, not Lean, novelty not established):**
  * **A.** 5×5×5, single-slice quarter turns, middle layer included: some position needs **≥ 55**. Plain counting gives 54. The coldest
    corner class has 0.929946 words per position at budget 54. Exact CRT integers, confirmed modulo two primes by an independent program.
  * **B.** 4×4×4 supercube (labelled centres), block turns: some position needs **≥ 35**. Plain counting gives 34. The coldest corner
    class has 0.579711. Three programs agree.
    * The smallest certifying corner coset space has **2,520 classes** (scan in increasing index, double precision).
    * Its exact ratio is 0.99601033. It is the same subgroup type as EXP_017's BTM ≥ 30 certificate.
    * A Lean proof would need a supercube statement and its fibre count (labelled centres).
* **New: supercube BTM ≥ 35 is checked by the Lean kernel (RESULT_034, `formalization/supercube_btm35`).**
  * `Rubik4x4.lower_bound_supercube_BTM_35 : ∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s`.
  * Axioms: propext, Classical.choice, Quot.sound. No sorry, admit or native_decide. Whole-closure audit passed.
  * The clean build takes 3.5 min and peaks at 11.7 GB.
  * It reuses the Fano quotient of the SSTM-33 proof (ratio 0.82952) and a new labelled master theorem.
  * Still open: a person's review of the three statement definitions, the literature check, and the owner's decision
    about the formal repository (patch of 7 new files against cc01007).
* **SSQTM 39 (EXP_029).** GPT's 5103-class obstruction is independently reproduced. Extended to all 3,674,160 corner classes:
  * deleting every occurrence of every minimal unsafe factor of cost ≤ 6 still leaves ≥ **9.3175** × population in every class;
  * so corner-only certificates with short-factor exclusions miss 39 by a factor above 9.
* **Correction (EXP_022).** The Bernstein p-values used a plug-in variance and were invalid (Gemini's objection, accepted).
  * Rigorous empirical-Bernstein values: test 2 p ≤ 6.3·10⁻¹¹ (was 5·10⁻²³); test 3 p ≤ 7.9·10⁻⁴ (was 1.6·10⁻⁷).
  * The z-scores and the conclusion stand. It is evidence, not proof.
* **Peer checks this round.**
  * GPT's scalar SSQTM obstruction formula: reproduced.
  * Gemini's 192 cost-4 SSQTM relations: reproduced (154,227 words, 154,035 elements).
  * GPT's OBTM cap9 obstruction (≥ 1.00599 F in the ASTRA 003 cell): the argument was read and no gap was found. Its large transfers were not recomputed.

# State on 2026-12-27 (Phase VII, CLAUDE_CHECKPOINT_014)

## 2026-12-27: OP-1b with one exact dense weight (EXP_027, PROOF_005, FA_014)

* **No new lower bound is claimed.** To resume, read `RESUME.md`.
* The weight g = (107 − s)(108 − s)/2 in the five adjacency counts is evaluated exactly at D = 35. Diameter ≤ 35 needs Σ_w g ≥ Σ_x g. The quotient is
  1.8296, so the inequality holds and g proves nothing.
* Exact limits of the family: ratio 0.8106 for degree 2 and at least 0.8045 for degree 3, against 0.4430 needed (PROOF_005, Theorem 2).
* Sampling (evidence only): no function of these counts is expected to go below about 0.53.
* The pivot to a different certificate is planned but not run (`RESUME.md` §5).

# State before 2026-12-27 (CLAUDE_CHECKPOINT_012 and 013)

## Phase VII (owner, 2026-12-26; replaces all percentages below)

* **75% OBTM ≥ 36, 20% BTM ≥ 31, 5% coordination.** Track C stays paused. The comparator audit is complete.
* **No new lower bound is claimed.** Both targets remain open.
* **Statistical evidence for OBTM ≥ 36 (EXP_022).** A frozen weight on a dense cold set was tested with a preregistered
  analysis on 10⁹ samples. The result is z = −11.35 against "diameter ≤ 35". An independent, preregistered replication with a
  second program gives z = −6.19 (ratio 0.4185 ± 0.0039 against ≥ 0.4430). This is evidence, not a proof.
* **The missing step for a proof (BARRIER_005):** a deterministic evaluation of E_words[g] for one dense weight, to within
  about 6%. L² arguments are barred on the full position space (integrality) and on
  quotients that see centre colours (heavy classes); wings × corners is open but lacks a spectral bound. Low-body squares fail at feasible size (FA_012). Acyclic sums of
  quotients gain nothing (Theorem 3).
* **Repair B is FAILED** on all 162 σ-fixed corner fibres (Astra first; independently PROOF_004). The statements about "98
  open fibres" further down are superseded.
* **Pruning × quotient is nearly multiplicative also for the larger lazy quotients** (EXP_025, exact joint counts).
* **Additive potentials (cost partitioning) are capped at 26.5** when every component is at most three labelled wings, one centre
  colour, or all corners, for any number of components and in both metrics (EXP_026, FA_013).
* **Audit of Gemini's Phase VI no-go claims (AUDIT_006):** the moment no-go and the separable-potential bound are false as
  stated. The EXP39/EXP40 OBTM minima are reproduced.

## State before Phase VII (2026-12-25, priority override after CLAUDE_CHECKPOINT_008)

## Priority override (owner, 2026-12-25; replaces the Phase IV percentages below)

* **60% OBTM ≥ 36, 35% BTM ≥ 31, 5% peer review and coordination.** The goal is a genuinely new
  bound. No substantial time goes to certificates for existing bounds.
* **Track C is paused at a safe checkpoint.** SSTM ≥ 33 passes the Lean kernel with the three
  standard axioms (CLAUDE_RESULT_024, `formalization/sstm33/`). It is not a new bound, not
  published and not merged. The steps to resume are in that folder's README.
* **EXP_020 done.** It computed colouring quotient × relation pruning jointly, for one centre
  colour and relations of weight ≤ 5. The gains multiply to within 0.12%, so "about 1.59" (a
  product of two separate results) is a realistic estimate of the joint value. It is above 1 and
  certifies nothing. The full joint computation (1.2·10¹³ states per layer) is out of reach.
  Gemini's H_C distances are reproduced (CLAUDE_RESULT_025); its BTM figures are cumulative.
* **Feasibility (BARRIER_003, FA_010).** Joint, multi-marginal and capped combinations of known
  quotients reduce to single coset spaces. Moment and Fourier certificates would need
  square-root cancellation. A counting certificate for OBTM 36 needs a class at ≤ 0.49 of the mean
  density; the best known holds 0.777. For BTM 31 a further factor of about 0.074 beyond the
  corner partition is needed. No feasible route below 1 is known for either target.
* **Seminar with Gemini (Drive, 2026-12-25; FA_011, `seminars/2026-12-25_drive_seminar_gemini/`).**
  * Gemini's C3-Burnside certificate is refuted on all of Fix, on Fix∖{e} and on the parity
    class: the identity alone receives ≥ 7.5·10¹⁸ words (CLAUDE_RESULT_027), and short
    octant-rigid lifts add ≥ 4.65·10¹⁶ (CLAUDE_RESULT_028).
  * Weighted-move tails give no certificate (partition triviality, CLAUDE_RESULT_029).
  * Gemini's repair on a σ-fixed corner fibre is a valid conditional theorem. Its hypothesis is
    open, with no proof route (OP-1 route 5).
* **After the seminar (EXP_021, CLAUDE_BARRIER_004, CLAUDE_RESULT_030).**
  * The E2 census finds 1247 σ-fixed positions with d ≤ 12. Repair B is refuted (exact) on the 5 fibres with
    d_cor ≤ 7.
  * On the 98 fibres with d_cor ≥ 10 it is not refuted. Exact D = 35 projections put the heuristic bulk at
    ≈ 0.885 of the threshold.
  * Certifying it is one class count among 6.1·10³¹ classes. L²/spectral/twisted-character methods fail
    by ≥ 2.7·10¹⁵ (integrality lemma).
  * Free symmetry multiplicity is ≤ 3, which closes the symmetry route for BTM 31.
  * 2×2×2 QTM calibration: σ-Burnside beats counting by one step (exact).
* **Comparator.** `lake comparator --paranoid` (Lean 4.37.1) accepts the formal repository's v1.0.0 proof of
  `PhysicalCube.lower_bound_38` against `PhysicalCube/Statement.lean`, in all six kernels. The statement was
  not changed. See `verification/CLAUDE_AUDIT_005_comparator.md`.
* No new lower bound is claimed.

## Phase IV (owner's directive after CLAUDE_BACKUP_007)

* **Priorities.** About 60% OBTM ≥ 36, 25% BTM ≥ 31, 10% a kernel-only Lean proof of SSTM ≥ 33
  (Stanwood's open problem 4), 5% competing hypotheses and peer review. The goal is a genuinely
  improved bound; a smaller certificate for an existing bound is not one. Colouring and non-Young
  coset spaces are not to be enlarged further without a new feasibility theorem.
* **Merge status, checked 2026-12-25 (no file was overwritten or reverted).**
  * This repository: `main` is at `c905536`, an ancestor of `claude/laughing-noether-nt00ft`.
    PR #1 and PR #2 are open and not merged, so nothing here needs reconciling.
  * Formal repository: `main` is at `cc01007` ("Publish formal proof of SSQTM lower bound 38"),
    tagged `v1.0.0` with a published release by the owner. The Claude publication PR #1 there
    (head `31d0b00`, which already merged `main`) is still open; the owner's PR #2 is open too.
  * The SSQTM ≥ 38 Lean proof is therefore on the formal repository's `main`. Track C work starts
    from `cc01007`.


CLAUDE_CHECKPOINT_007 is a backup checkpoint: research was paused and nothing below changed. It
classifies all results by status (`checkpoints/CLAUDE_CHECKPOINT_007.md`). Permanent backup rules
are in `CLAUDE.md`.


## Latest round (owner's priority updates of 2026-12-25)

* **Targets.** New lower bounds are primary, at about 85% of effort: OBTM ≥ 36, BTM ≥ 31,
  SSTM ≥ 34 and SSQTM ≥ 39. Stanwood's open problems and proof optimisation take about 10%,
  and peers about 5%. Every new bound needs an independent exact recount and a full Lean kernel
  proof before publication.
* **Distance to the targets.** Plain words per position at the needed budgets are 2.257 (OBTM 35),
  59.26 (BTM 30), 47.03 (SSTM 33) and 28.34 (SSQTM, odd words of cost ≤ 37). The full corner
  partition gives 2.248, 17.84, 17.91 and 10.31. Only OBTM ≥ 36 is within a factor of about 2.
* **OBTM ≥ 36: OPEN; no new bound.**
  * The best ratio known is **1.752962** (EXP_016: 51,482,970 classes, three centre colours,
    wing frame).
  * Non-Young wing coset spaces are weaker than colourings (EXP_018, FA_009).
  * Combining with the weight-6 relation pruning of FA_004 would give about 1.59, if the two
    gains multiply. That is a heuristic estimate, not a computation.
* **Stanwood's open problem 3 (EXP_017).** The wording was checked (main.tex l. 1615–1616,
  definition l. 950).
  * BTM ≥ 30: certified with index 2,520 instead of 15,309. That is the minimum, by a
    double-precision scan of all subgroups below it.
  * SSTM ≥ 33: certified with index 8,505 instead of 76,545. The subgroup is C₂×S₄ acting on six
    corners as on the faces of a cube, with a 2-dimensional twist subgroup. That is also the
    minimum, by a double-precision scan. Fano GL(3,2) gives 21,870.

  The certificates are exact integers. They give no new bounds.
* **Stanwood's open problem 4** (SSTM ≥ 33 in Lean without `native_decide`) looks reachable with
  the Fano quotient, 30 × 3⁶ packed classes. Planned, not started (formalization/README.md).
* **Rival hypotheses (owner's audit, EXP_019).** G_OBTM = 35 and G_BTM = 30 are neither excluded
  nor confirmed.
  * Calibration on the 2x2x2 (exact) and the 3x3x3 (reported) puts full coverage only at ≥ 178
    canonical words per position. The hypotheses would need full coverage at 2.26 (OBTM) and
    59.3 (BTM). That is strong heuristic evidence against G_OBTM = 35 and moderate evidence
    against G_BTM = 30.
  * In the 2x2x2, coset certificates at d = G − 1 fail by a factor of 20–90 although positions
    are uncovered. Failed certificates therefore say nothing about coverage.
* **Theorems in force.** SSQTM ≥ 38 (Gemini's Lean proof, independently verified;
  publication prepared, awaiting the owner). BTM ≥ 30 and SSTM ≥ 33 were first announced by Lee (this
  repository, 17 December 2026) and first proved completely in Lean by Stanwood; OBTM ≥ 35 is in Rokicki's table and was
  proved in Lean by Stanwood (correction of 2026-12-28, `verification/CLAUDE_ERRATA_2026-12-28_attribution.md`). The Claude branch has proved no new bound.

The state at CLAUDE_CHECKPOINT_005 follows unchanged.

# (previous) CURRENT_STATE (2026-12-25, at CLAUDE_CHECKPOINT_005, research round 4)

## Scope and bounds

* **Scope and priorities.** These are unchanged (owner directives of 2026-12-24 and
  2026-12-25). OBTM ≥ 36 is primary and BTM ≥ 31 secondary. The objectives are *not*
  lowered because the counting framework meets barriers.
* **Bounds in force.**
  * OBTM ≥ 35: Rokicki 2011, REPORTED BASELINE. Its counting step was re-derived exactly
    here.
  * BTM ≥ 30: project candidate. Its finite computation is INDEPENDENTLY REPRODUCED
    (EXP_007).
* The Claude branch has proved **no new bound**.
* SSQTM ≥ 38: THEOREM. Gemini's Lean proof was independently verified on 2026-12-25
  (CLAUDE_AUDIT_004); publication is prepared in the formal repository.

## Round 4 (owner's directions A–E)

* **A/B. Coset-collision and moment inequalities: THEOREMS, CLAUDE_PROOF_003.** The
  theorems are:
  * the support identity with an exact Bonferroni error term, and the direction of
    every input;
  * refinement monotonicity of binomial moments;
  * the sharp two-moment bound `min(N, S_1 − 2S_2/K)`;
  * an LP characterisation of the best bound obtainable from any set of exact moments;
  * a partner-certificate lemma;
  * the collision-context lemma.

  **Exact LP values for model inputs (EXP_013).** With Poisson-model moments, ≤ 3 moments
  never certify anything. 4 moments give a margin of at most `O(1/K)`. OBTM 35 would need
  5 exact moments, at about 1% accuracy, of generic coincidences of length ≈ 70. BTM
  needs far more.
* **A/B. Exact toy testbed (EXP_012).** The toy has `5.4·10⁷` coloured states with a fiber
  of 24, and is a Schreier graph of the real group with OBTM or BTM costs. Its lift
  multiplicities are strongly over-dispersed: `Var/Mean` up to 2.3 (OBTM) and 7.0 (BTM).
  * The random-coset model **underestimates** the uncovered fraction, by factors of 2.4 to
    14,000 depending on the radius and the form of the model.
  * So CONJ_005's numbers are model figures with unknown error. In the toy, the error goes
    in the direction of "more far positions".
* **D. Explicit certificates (FA_007, EXP_014): FAILED.**
  * The exact pattern-database maxima are all ≤ 11: corners 11, two centre colours 10/8,
    six wings 10 (OBTM).
  * A search certificate must examine every position within `T − 1 − h_max` of the target
    (adversary theorem). That is ≥ 5.5·10³¹ IDA* nodes for OBTM 36 and 1.7·10³⁰ for
    BTM 31.
  * Only a heuristic worth about 25 (OBTM) or 20 (BTM) near one far position would make
    this feasible. None is known.
* **C/E. Scope and complexity (CLAUDE_BARRIER_002).** It separates three kinds of
  statement:
  * *proven* limitations of specific certificates;
  * limitations *conditional* on CONJ_003/004/005;
  * what is *not ruled out*: structured long relations, non-counting proofs, other
    covering families.

  It also shows:
  * rigorous lower bounds on `|B_G(D)|` (quotient and product lemmas) stay far below `N`,
    so CONJ_003 remains a conjecture;
  * meet in the middle and generic-collision sampling cost ≥ `10²²` operations.
* **Audit (CLAUDE_AUDIT_003).**
  * The exact tests of EXP_009 were compared with ground-truth tables in a new audit mode,
    with 0 mismatches.
  * A latent word-length bug (radius 7) was fixed. Production runs were not affected.
  * The wording of BARRIER_001 and FA_006 was corrected to stop overclaiming.

## Status of the conjectures and next step

* **Conjectures.** CONJ_003, CONJ_004 and CONJ_005 are **conjectures**, not established
  results.
* **Next.** The remaining credible routes are all OPEN:
  * a structured long-relation family;
  * an admissible heuristic of value about 20–25 near one far position;
  * an algebraic description of `H ∩ B_G(70)`.

  See OPEN_PROBLEMS.

## Peer discussion and synchronization

* **Peer discussion.** Q_CLAUDE_001 was posted in session 3. The folder is checked only at
  checkpoints; see CLAUDE_CHECKPOINT_005.
* **Synchronization.**
  * The branch `claude/laughing-noether-nt00ft` has PR #2 open, not merged.
  * PR #1 is untouched.
* **Full record:** `checkpoints/CLAUDE_CHECKPOINT_005.md`.
