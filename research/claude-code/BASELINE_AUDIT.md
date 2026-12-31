# BASELINE_AUDIT — CLAUDE_AUDIT_001 (2026-12-24)

Scope after the owner's priority override: **BTM and OBTM lower bounds**.
Other metrics are recorded only for discrepancies already found.

Sources read: repository `README.md`, `DEFINITIONS.md`, `PROOFS.md`,
`QUARTER-TURNS.md`, `LITERATURE.md`, `RESEARCH-UPDATE-2026-12-20.md`,
`audit/AUDIT.md`, `experiments/README.md`, `experiments/census.cpp`,
`experiments/quarter/{README.md,even.py}`, `experiments/runs/README.md`,
`experiments/results/*.txt`, `solver/{two,transfer,quarters,bt49,bt49/tail}/README.md`,
`solver/transfer/{WIDE,CONVENTIONS}.md`, `formal/TRANSFER.md`.
Google Drive `00_SHARED` (16 files listed): read `01_Formal_Group_and_Move_Metrics.md`,
`01_Literature_Survey_4x4x4_Gods_Number.md`, `10_Certified_Audit_…`,
`11_End_to_End_Mathematical_Soundness_Audit_…`, `09_Checkpoint_Proof11_…`,
`exp29_all_metrics_certified.log`; `exp29_certified_multipath_prover.cpp` was
fetched but not reviewed. Not read: `exp30_soundness_audit.log`,
`08_Checkpoint_…`, the four `exp29_*_witnesses`, `exp28b_*`, `exp29_sha256_manifest`.

## 1. Exact definitions (verified against PROOFS.md §2 and recomputed)

Visible 4×4×4 (six colors, same-color centers indistinguishable), modulo the 24
proper rotations; anchor = corner at (0,0,0) in its solved pose. One move =
one axis, a set of layers, angle ±90° or 180°, cost 1.

| Metric | Layer sets per axis (layers 0..3) | Anchored distinct moves | Per-axis cost table `K[k][r]` (r = power of positive outer face), CLAUDE_EXP_001 |
|---|---|---:|---|
| **OBTM** (h-w) | nonempty proper intervals touching an exterior face: {0},{3},{0,1},{2,3},{0,1,2},{1,2,3} | 27 | k=1: 0 3 3 3 · k=2: 9 6 6 6 · k=3: 6 7 7 7 (row sums 9, 27, 27) |
| **BTM** (h-b) | all nonempty proper intervals | 54 | k=1: 9 3 3 3 · k=2: 6 12 13 12 · k=3: 0 1 0 1 (row sums 18, 43, 2) — matches PROOFS.md |

The OBTM table is not printed in the repository; it was computed here by BFS on
the 64 normalized residues. Note `K_OBTM[1][0] = 0`: **every OBTM move turns
the corners**, which explains the near-uniform corner fibers found in
CLAUDE_EXP_001.

Exact-weight canonical word counts (CLAUDE_EXP_003, exact integers) agree with
Norskog's reported position counts through depth 2 (OBTM) and depth 1 (BTM):

| d | OBTM words | OBTM positions | BTM words | BTM positions |
|---:|---:|---:|---:|---:|
| 3 | 11745 | 11742 | 79278 | 78649 |
| 4 | 243486 | 243152 | 3032502 | 2973289 |

The BTM depth-4 position count 2,973,289 is reported both by Norskog and by the
repository's `audit/shallow_audit.log` (3,054,063 − 80,774) — consistent.

## 2. Strongest lower bounds and their status

| Claim | Source | Assumptions | Status in this branch |
|---|---|---|---|
| OBTM G ≥ 35 | Rokicki 2011 (forum node 236), global counting | canonical words, half turn = 1 | **REPORTED BASELINE**; consistent with CLAUDE_EXP_001: total words ≤ 34 / population = 0.10888 < 1 (floating point) |
| BTM G ≥ 29 | Rokicki 2011 | same | REPORTED BASELINE |
| BTM G ≥ 30 | this repository (v0.1, 2026-12-17; v1.0.0 preprint) — corner-conditioned counting at rank 123080 | legality theorem; exact count `1007574467656414230685562627103782860668 < F` | **REPORTED BASELINE (project candidate, not peer reviewed)**. Floating-point reproduction by an engine written in this branch (CLAUDE_EXP_001: ratio 0.50019 at rank 123080, min 0.41479). Exact rerun of the repository verifier: CLAUDE_EXP_002 (see EXPERIMENT_LOG). |
| SSTM G ≥ 33 | this repository | same | not in current scope; EXP_001 target ratio 0.69841 consistent |

No stronger rigorous OBTM or BTM lower bound was found in the sources read.

## 3. Discrepancies between the directive summary, the repository and Drive

* **D1 (BQTM/ATM upper bounds).** The Phase II directive lists “BQTM ≤ 77” and
  “ATM ≤ 48”. Drive document `11_End_to_End_…` (Proof 11) itself **retracts**
  both to 79 and 49 (conditional), because Rokicki's BTM stage-3 “−1” saving was
  used without justification. The repository instead reports BQTM ≤ 75
  (conditional, different chain). Out of current scope; recorded only.
* **D2 (SSQTM/OBQTM upper bounds).** Directive/Drive: SSQTM ≤ 81, OBQTM ≤ 84,
  conditional on Rokicki 2015 stage-3 diameters *and* an unresolved PLL-parity
  target equivalence (Drive Proof 11 §2 flags this). Repository: SSQTM ≤ 82,
  OBQTM ≤ 85, conditional on Byun/Lv stage coverage. Two different conditional
  chains; neither is a standalone proof. Out of scope. Combining Drive's stage
  1+2 with the repository's stage 3 *might* give SSQTM ≤ 79 / OBQTM ≤ 82. That
  is recorded only as the unverified **CLAUDE_CONJ_002**, whose crux is the
  interface between Drive's stage-2b target and the repository's E (cut bit).
* **D3 (unlocated claims).** “Centers-only ATM 17 → 16”, “96-sticker SSTM ≥ 16 and
  SSQTM ≥ 20” were not found in the sources read. 51,482,970 appears in the Drive
  literature survey as Scherphuis's two-opposite-centers stage size. Status: UNLOCATED.
* **D4 (ATM lower bound).** Drive survey: ATM ≥ 22 by counting. CLAUDE_EXP_001 is
  consistent (global ratio 0.0262 at budget 21) and shows corner conditioning
  does not give 23 (min fiber ratio 2.06 at 22). Out of scope.
* **D5 (OBQTM lower bound).** Directive “OBQTM ≥ 41” agrees with Rokicki/Hoey.
  CLAUDE_EXP_001 indicates corner conditioning + corner-sign parity gives 41 and not
  42 (no even fiber deficient at 40). Out of scope.

## 4. Verification gaps relevant to BTM/OBTM

1. BTM 30 depends on (a) the legality theorem / sticker order computation,
   (b) the coverage lemma (PROOFS.md §2), (c) one exact big-integer evaluation.
   (c) has two repository implementations written in the same research session
   plus an AI-assisted reproduction; this branch adds a floating-point
   reproduction and an exact rerun (EXP_002). No human review exists.
2. Lean is unavailable in this container, so `formal/verify.sh` was not rerun.
3. OBTM 35 (Rokicki) is a global count; no OBTM-specific exact integer table is
   in the repository. CLAUDE_EXP_001 is floating point only.
