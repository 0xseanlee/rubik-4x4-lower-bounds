# CLAUDE_CHECKPOINT_002 — corrected migration checkpoint (2026-12-24 UTC)

Supersedes CLAUDE_CHECKPOINT_001, which is kept with an errata banner.

* **Project:** 4×4×4 Rubik's Cube God's Number Research — Phase II (owner 0xseanlee)
* **Branch:** `claude/exciting-meitner-npfw3n` on `0xseanlee/rubik-4x4-lower-bounds`.
  It is pushed, and the remote HEAD was verified as `be0cf12` before this
  revision. It is a managed branch: the name `research/claude-code` was never
  pushed.
* **History:** `c905536` (= `main`) → `7ec53f7` (checkpoint 001 content) →
  `be0cf12` (hash pointer) → **the commit adding this file** (rev. 2
  corrections). Its hash is in PR #1 and in the Drive description of this
  file's copy. Nothing was rebased, amended or force-pushed.
* **PR:** https://github.com/0xseanlee/rubik-4x4-lower-bounds/pull/1 is open and
  **not merged**. The repository has no CI. Migration does not wait for review.
* **Research directory:** `research/claude-code/`

## 1. Objectives (owner priority override, in force)

1. OBTM lower bound beyond **35**, immediate target **36**.
2. BTM lower bound beyond **30**, target **31**.

Everything else, including all upper bounds, is suspended unless it serves 1–2.

## 2. Established results

| Item | Status |
|---|---|
| OBTM ≥ 35 (Rokicki 2011) | REPORTED BASELINE; consistent with CLAUDE_EXP_001 (global ratio 0.10888 at budget 34) |
| BTM ≥ 30 (project candidate, PROOFS.md) | REPORTED BASELINE. Repository verifier re-executed byte-identically (CLAUDE_EXP_002; same code, not independent). Floating-point agreement from a separately written engine (CLAUDE_EXP_001) |
| CLAUDE_PROOF_001, reduced-factor covering lemma | THEOREM (elementary, draft, unreviewed) |
| CLAUDE_PROOF_002, wing-sign refinement lemma | THEOREM (elementary, draft, unreviewed) |
| CLAUDE_RESULT_001: corner conditioning cannot give OBTM 36 (every fiber ≥ 2.2482·F at 35) | EXPERIMENTAL EVIDENCE (float) |
| CLAUDE_RESULT_002: corner conditioning misses BTM 31 by 17.844× (best fiber at 30) | EXPERIMENTAL EVIDENCE (float) |
| OBTM per-axis cost table `K`: (0,3,3,3), (9,6,6,6), (6,7,7,7) | computed (EXP_001) |

**No new lower bound has been proved by the Claude branch.**

## 3. Corrections in this revision (CLAUDE_AUDIT_002)

* **E1.** FA_002 rev. 1 said wing-sign refinement gains “at most 2×”. That is
  **false**. The refinement wins iff some fiber has minority wing-sign share
  `σ(u) < F/(2B(u))`, i.e. < 2.80% for BTM at 30 and < 22.24% for OBTM at 35.
  There is no a-priori cap, and the gain is 1 when the split is balanced.
  No proof or conclusion depended on the false sentence.
* **E2.** The growth rate must fall by **2.30%** for OBTM (20.7305 → ≤ 20.254)
  and by **9.16%** for BTM (38.2510 → ≤ 34.748). Rev. 1's 2.35% / 10.1% were the
  factors minus one. No conclusion changes.
* **E3.** CLAUDE_EXP_002 was relabelled from “INDEPENDENTLY REPRODUCED” to
  “REPORTED BASELINE, re-executed”.
* **E4/E5.** The push and Drive statuses are corrected (§6).
* **E6.** SSQTM ≤ 79 / OBQTM ≤ 82 is recorded **only as CLAUDE_CONJ_002, an
  unverified conjecture**, not an upper bound. It composes Drive exp29 stage
  1+2 (25 / 26) with the repository's stage 3 (28 / 30) and 3×3 QTM 26. Its
  crux premise P2 is that Drive's stage-2b endpoints lie in the repository's
  entrance E, including the cut bit. P2 is unverified, and Drive Proof 11 itself
  flags the related parity issue. It is out of scope while the override holds.

## 4. Unverified claims and hypotheses

* CLAUDE_CONJ_001: middle-block half turns on different axes commute in the
  labeled group. The hand derivation (OPEN_PROBLEMS OP-4) is complete and was
  re-checked in the audit. It matches the 3 BTM depth-2 coincidences, but has no
  machine check.
* CLAUDE_CONJ_002: see E6.
* H1 (OP-1): relation pruning with group relations up to weight 6 reduces the
  OBTM covering count at 35 by ≥ 2.26×. **Unmeasured.** The prior evidence is
  weak: visible redundancy at depth 4 is only 0.137%.
* H2 (OP-2): BTM's higher short-relation density (1.95% visible redundancy at
  depth 4) gives a substantial factor. A factor of 17.8 looks out of reach.
* Directive-versus-source discrepancies: BASELINE_AUDIT §3 (D1–D5).

## 5. Experiments, failed approaches, counterexamples

| ID | What | Artifact |
|---|---|---|
| CLAUDE_EXP_001 | float corner-fiber margins, 7 metrics | `experiments/exp001_margins/`, `results/CLAUDE_EXP_001_*.txt` |
| CLAUDE_EXP_002 | re-execution of `experiments/verify.sh` (passed) | `experiments/exp002_baseline_rerun/`, `results/CLAUDE_EXP_002_baseline_verify.log` |
| CLAUDE_EXP_003 | exact word counts vs reported shells | `experiments/exp003_shallow_redundancy/`, `results/CLAUDE_EXP_003_shallow_redundancy.txt` |

* Failed approaches: FA_001 (corner conditioning for OBTM 36) and FA_002
  (corner conditioning for BTM 31; rev. 2 with erratum).
* No counterexample to any baseline claim has been found.

## 6. Synchronization status (confirmed)

* **GitHub:**
  * The push was refused (HTTP 403) at ~13:00Z. It succeeded after the owner's
    permission change.
  * `git ls-remote` and the GitHub API both showed the remote HEAD at
    `be0cf12cbcb32ebbd9480dd00d9e7d9e5b4f769d`, 2 commits ahead of `main`, with
    all 28 files under `research/claude-code/`.
  * PR #1 is open, mergeable and clean.
* **Google Drive:** three backups were created at 13:03Z and re-listed at 15:11Z.
  * `02_CLAUDE/claude-checkpoint-001.bundle` (`1m-7stfqPsTK-wAJ0K4oKSaNzkwLpv7aI`, 877,351 B)
  * `02_CLAUDE/research-claude-code-checkpoint-001.tar.gz` (`1AXJFPaLNHDHp_SDdjoFOzgig073Gp6Mt`, 26,844 B)
  * `05_CHECKPOINTS/CLAUDE_CHECKPOINT_001.md` (`1Pkun-gd7S_bHd4Q8ohbyHuCjMsM3Gqq9`, 6,778 B)

  Notes:
  * Sizes match the local files. Content hashes are **not** verified on the
    Drive side, because the metadata has no checksum.
  * These backups are preserved. Delete is deliberately untested.
  * The connector cannot replace file content, so revisions are added as new
    files.
  * A copy of this file, `CLAUDE_CHECKPOINT_002.md`, is uploaded to
    `05_CHECKPOINTS` after this commit is pushed. Its Drive ID and commit hash
    are reported in PR #1.

## 7. Remaining verification gaps

1. Exact (integer) OBTM table (OP-5). It is required before any OBTM claim.
2. Sticker-model machine check of CLAUDE_CONJ_001 and of CLAUDE_PROOF_001 Lemma 2.
3. Human review of CLAUDE_PROOF_001 and CLAUDE_PROOF_002.
4. BTM ≥ 30 is only re-executed by the project's code plus a floating-point
   engine modeled on it. There is no fully independent exact reimplementation
   and no human review.
5. No Lean: formalization deferred (Lean 4.12.0 not installed).
6. The Drive backups' content hashes are unverified (size only).
7. CLAUDE_CONJ_002 premises P1–P5 (out of scope).

## 8. Blockers and limits

* No blockers.
* Limits: 15 GiB RAM, 4 cores, no swap.
* Missing tools: Lean, SAT solver, sympy, `/usr/bin/time`.
* The GitHub MCP server is unavailable; `gh api` works.

## 9. Next concrete mathematical steps (in order)

1. **EXP_004.** Exact labeled-group ball of alternating syllable words:
   * OBTM to weight 5 (5.30·10⁶ words), then 6 (1.10·10⁸);
   * BTM to weight 4 (3.11·10⁶), then 5 (1.19·10⁸).

   Store exact 3×64-bit keys, with no hash-only equality. Output the group
   shell ratios versus the canonical 20.7305 / 38.2510.
2. **EXP_005.** Minimal reducible words, plus a replay certificate `y | y'`
   with an independent sticker verifier.
3. **EXP_006.** Growth and counts of the pruned language at OBTM weight 35 and
   BTM weight 30. Go to exact arithmetic only if the float estimate is below
   the population by ≥ 10%.
4. **EXP_007.** Wing-sign split `(u,s)` survey for **both** metrics, with
   thresholds 22.24% (OBTM 35) and 2.80% (BTM 30). Cheap, about 1.2 GB.
5. **EXP_008.** Exact OBTM integer census.

## 10. Continuation commands

```sh
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds.git
cd rubik-4x4-lower-bounds
git fetch origin claude/exciting-meitner-npfw3n
git checkout claude/exciting-meitner-npfw3n
git log --oneline -4          # expect the rev. 2 commit on top of be0cf12
nproc; free -g; df -h /; g++ --version | head -1; python3 --version; which lean lake z3 cadical
cd research/claude-code/experiments/exp001_margins
g++ -O3 -march=native -fopenmp margins.cpp -o /tmp/margins
/tmp/margins OBTM && /tmp/margins BTM      # ~7 s each, ~0.6 GB; compare with results/
cd ../exp003_shallow_redundancy && python3 -I redundancy.py
cd ../../../.. && sh experiments/verify.sh   # ~2.5 min; exact SSTM 33 / BTM 30 integers
```

If GitHub is unreachable, restore from the Drive bundle. It contains history up
to `be0cf12`; the rev. 2 commit is on GitHub only, plus this file's Drive copy.

```sh
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds.git && cd rubik-4x4-lower-bounds
git fetch /path/claude-checkpoint-001.bundle claude/exciting-meitner-npfw3n:claude/exciting-meitner-npfw3n
```

## 11. Continuation prompt for the new session (paste verbatim)

> You are the Claude research branch of the 0xseanlee 4×4×4 Rubik's Cube
> God's-number project (Phase II). Repository `0xseanlee/rubik-4x4-lower-bounds`.
>
> **Branch and repository rules**
> * Work only on branch `claude/exciting-meitner-npfw3n`, and continue its
>   history. Never merge into main, never force-push, never rewrite history.
> * Modify only `research/claude-code/`.
> * PR #1 is open. Do not merge it. Do not wait for reviews.
> * Google Drive (root `1SLqJAb1fJXKtRwiofMW2stLSc33GJy5r`, `02_CLAUDE`,
>   `05_CHECKPOINTS`) is a secondary, append-only copy. Never trash the existing
>   backups, and never let Drive block research.
>
> **Scope (owner priority override)**
> * Only lower bounds for OBTM (current 35, target 36) and BTM (current 30,
>   a project candidate; target 31).
> * Upper bounds and the other metrics are suspended.
>
> **Read first**, in `research/claude-code/`:
> * `checkpoints/CLAUDE_CHECKPOINT_002.md`
> * `OPEN_PROBLEMS.md`
> * `RESEARCH_PLAN.md`
> * `PROOF_LEDGER.md`, including its errata
> * `verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`
> * `proofs/CLAUDE_PROOF_001_reduced_factor_covering.md` and
>   `proofs/CLAUDE_PROOF_002_wing_sign_refinement.md`
>
> **Settled facts**
> * Corner-conditioned counting alone is insufficient for both targets:
>   * OBTM at budget 35: every fiber has ≥ 2.2482·F words.
>   * BTM at budget 30: the best fiber has 17.844·F words.
> * Equivalently, the effective growth rate must fall by 2.30% (OBTM) or 9.16%
>   (BTM).
> * Wing-sign refinement has no a-priori cap. It wins iff some fiber has
>   minority sign share below 22.24% (OBTM 35) or 2.80% (BTM 30).
> * SSQTM ≤ 79 / OBQTM ≤ 82 is only the unverified CLAUDE_CONJ_002. Do not cite
>   it as a bound.
>
> **Start with RESEARCH_PLAN Phase 1, CLAUDE_EXP_004**
> * Build an exact C++ enumeration of the anchored *labeled* group ball under
>   alternating syllable words: OBTM to weight 5–6, BTM to weight 4–5.
> * Use exact keys (no hash-only equality).
> * Measure group shell ratios against 20.7305 / 38.2510.
> * Then extract minimal reducible words with a replay certificate
>   (CLAUDE_PROOF_001).
> * Then estimate the pruned-language count at OBTM weight 35 and BTM weight 30.
> * In parallel, run the cheap wing-sign split survey (EXP_007) for both metrics.
>
> **Standards**
> * Before using any memory note, check it against the repository.
> * Status labels: THEOREM / COMPUTATIONALLY CERTIFIED / INDEPENDENTLY
>   REPRODUCED / REPORTED BASELINE / EXPERIMENTAL EVIDENCE / CONJECTURE /
>   FAILED / OPEN.
> * Re-executing the same code is not independent reproduction.
> * Never fabricate outputs, hashes or citations.
> * Log every run in `EXPERIMENT_LOG.md`, continuing IDs from CLAUDE_EXP_004.
> * Commit and push regularly.
> * Save CLAUDE_CHECKPOINT_003 before resource limits are reached.
> * Write artifacts in English. Report progress to the owner in Traditional
>   Chinese, separating 已證明 / 已獨立驗證 / 計算證據 / 尚未驗證 / 猜想 /
>   失敗方法 / 下一步.

## 12. Digests

`../CHECKPOINT.md` § Digests (SHA-256 of every file in `research/claude-code/`
except the checkpoint pointer and checkpoint files, computed at commit time).
