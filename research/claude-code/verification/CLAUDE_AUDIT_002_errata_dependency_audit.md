# CLAUDE_AUDIT_002 — Errata and dependency audit (2026-12-24)

Scope: every file in `research/claude-code/` as of commit `be0cf12`. Method:
* re-read each claim;
* grep for the affected phrases and numbers;
* recompute every derived figure with Python;
* check each correction against every document that cites it.

Original history is preserved. Commits `7ec53f7` and `be0cf12` are not
rewritten, and the corrections are in a new commit on top.

## Errata

| # | Location (rev. 1) | Error | Correction | Severity |
|---|---|---|---|---|
| E1 | `failed-approaches/FA_002_…` | “Wing-sign refinement alone can gain at most 2×” | No a-priori cap. Wins iff some fiber has minority wing-sign share `σ(u) < F/(2B(u))` (≤ 2.80% for BTM at 30, ≤ 22.24% for OBTM at 35). Proof in the FA_002 erratum. | Mathematical error in a negative-result note; no dependents |
| E2 | `EXPERIMENT_LOG.md` EXP_003, `OPEN_PROBLEMS.md` OP-1/OP-2, FA_002 | “≈ 2.35% / ≈ 10.1% growth reduction per unit weight” | These are the factors minus one (`r^(1/d) − 1`). The required reduction of the growth rate is `1 − r^(−1/d)`: **2.30%** for OBTM global (20.7305 → ≤ 20.254; 2.29% for the best fiber) and **9.16%** for BTM best fiber (38.2510 → ≤ 34.748). The per-unit-weight comparison “≈4.3×” becomes ≈4.0× | Quantitative mislabel; conclusions unchanged |
| E3 | `PROOF_LEDGER.md` CLAUDE_RESULT_003, `experiments/exp002_baseline_rerun/README.md` | Labelled “INDEPENDENTLY REPRODUCED” | It re-ran the project's own code in a new environment. Relabelled REPORTED BASELINE (re-executed). | Overstated status |
| E4 | `checkpoints/CLAUDE_CHECKPOINT_001.md` §1, §7 | “Research branch (pushed)”; “Blockers: none” | When written, the push was refused (HTTP 403). It succeeded later on 2026-12-24 after the owner changed the GitHub App permissions; the remote HEAD was verified as `be0cf12`. | Inaccurate status |
| E5 | `CLAUDE_CHECKPOINT_001.md` §6, `ENVIRONMENT.md`, `OPEN_PROBLEMS.md` | Drive copy “not done”; CRUD test “not yet performed” | Drive creates done and confirmed; see the Drive status section below | Stale status |
| E6 | (not recorded) | An idea in the owner report: SSQTM ≤ 79 / OBQTM ≤ 82 | Recorded strictly as CONJECTURE `proofs/CLAUDE_CONJ_002_…`, premises P1–P5 | Missing record |

## Dependency check

* **E1.** No proof, ledger row, experiment or plan step cited the sentence.
  CLAUDE_PROOF_002 §4 and OPEN_PROBLEMS OP-1 item 3 already used the correct
  thresholds. FA_002's FAILED verdict (corner conditioning alone) depends only on
  CLAUDE_EXP_001's numbers, so it is unchanged. Effect: the wing-sign test
  (OP-3) is now explicitly in scope for BTM as well as OBTM.
* **E2.** No go/no-go decision depended on these percentages, and every
  conclusion (both gaps are large) stands. RESEARCH_PLAN's decision rule uses
  counts, not these percentages.
* **E3.** No conclusion depended on the label. BTM ≥ 30 remains REPORTED
  BASELINE (project candidate).
* **E4, E5.** Status only.
* **E6.** It concerns upper bounds, which are suspended. Nothing in the
  BTM/OBTM lower-bound work depends on it. BASELINE_AUDIT D2 now points to it.
* **Checked and correct, unchanged:**
  * CLAUDE_PROOF_001: Lemma 1, Lemma 2 and the theorem's case analysis were
    re-read.
  * CLAUDE_PROOF_002: the population count, the move signs and the §4
    thresholds were recomputed: 1/(2·2.2482) = 0.22240, 1/(2·17.844) = 0.02802.
  * CLAUDE_EXP_001: min/avg 0.99606; OBQTM “41 not 42” reasoning. Even fibers
    satisfy count(40) = count(41) ≥ min at 41 = 5.6552.
  * CLAUDE_CONJ_001: the derivation in OP-4 was re-checked. Corners lie in
    neither block, no wing lies in both, the shared ±z centers are mapped
    within themselves by commuting 180° rotations, and pieces in exactly one
    block stay outside the other. The hand argument is complete. It stays
    CONJECTURE until it is machine-checked on the sticker model.

## Drive status, confirmed

All values below were observed through the Drive connector.

Uploaded 2026-12-24T13:03Z and re-listed at 15:11Z; all three are present and
not trashed:

| Folder | File | Drive ID | Size (bytes) | Local SHA-256 |
|---|---|---|---:|---|
| 02_CLAUDE | `claude-checkpoint-001.bundle` (full history; branch at `be0cf12`, `main` at `c905536`) | `1m-7stfqPsTK-wAJ0K4oKSaNzkwLpv7aI` | 877351 | `25cfd0bea95a89d5463dfc782a57745403b0256ae260baa025106fd8c2463854` |
| 02_CLAUDE | `research-claude-code-checkpoint-001.tar.gz` | `1AXJFPaLNHDHp_SDdjoFOzgig073Gp6Mt` | 26844 | `e91ff2384b4a0c6a5fd165e99fa0a1df626fbff75592113f2bec577129eceaef` |
| 05_CHECKPOINTS | `CLAUDE_CHECKPOINT_001.md` | `1Pkun-gd7S_bHd4Q8ohbyHuCjMsM3Gqq9` | 6778 | `97d8b4dbbf04c19bd2ddb6506bf83c29aee163a4ae587a452c19943f1aeebe80` |

* Drive sizes equal local sizes. **Content hashes were not verified on the Drive
  side**: the connector's metadata exposes no checksum, and the files were not
  downloaded back.
* Drive reports the bundle's MIME type as `text/plain`. The bytes were uploaded
  as `application/octet-stream`.
* Capabilities:
  * Files this connector created have `canEdit = true` and `canTrash = true`.
  * Pre-existing files have `canEdit = false` and `canTrash = false`.
  * Folders accept new children.
* CRUD summary:
  * Create: works.
  * Read: listing and metadata work; content reads of shared docs work.
  * Update: the connector's `update_file` changes metadata only, so there is
    no in-place content update. A revised checkpoint is a new file
    (append-only).
  * Delete: not tested, deliberately, to preserve the backups.
* With the GitHub push working again, Drive is a secondary copy.
