# CLAUDE_CHECKPOINT_001 — migration checkpoint (2026-12-24 UTC)

> **SUPERSEDED by `CLAUDE_CHECKPOINT_002.md` (2026-12-24).** The text below is
> preserved unchanged from commit `7ec53f7`, except for this banner. Known errors
> in it (details in `../verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`):
> (E4) §1 says the branch was “pushed” and §7 says “none blocking”, but at that
> time the push was refused with HTTP 403. It succeeded later, after the owner
> fixed permissions. (E5) §6 says the Drive copy was not done. That was true when
> written but became stale: three Drive files were created at 13:03Z, after this
> file was committed. (E1, via FA_002) The “at most 2×” wing-sign
> claim in FA_002 rev. 1 was false. (E2) The growth reduction is 2.30% / 9.16%,
> not 2.35% / 10.1%.


* **Project:** 4×4×4 Rubik's Cube God's Number Research — Phase II (owner 0xseanlee)
* **Research branch (pushed):** `claude/exciting-meitner-npfw3n` (managed branch; the
  directive's preferred name `research/claude-code` exists only as an unused local
  branch in the old container and was never pushed)
* **Base commit:** `c905536` (“Link v1.0.0 preprint and add citation metadata”, = `main`)
* **Checkpoint commit:** the commit that adds this file; its hash is recorded in
  `../CHECKPOINT.md` by the follow-up commit.
* **Research directory:** `research/claude-code/`

## 1. Current mathematical objectives (owner priority override)

1. Improve the OBTM lower bound beyond **35** (immediate target **36**).
2. Improve the BTM lower bound beyond **30** (target **31**).
Everything else is suspended unless it serves these two.

## 2. Established results (with status)

| Item | Status |
|---|---|
| OBTM ≥ 35 (Rokicki 2011) | REPORTED BASELINE; consistent with CLAUDE_EXP_001 (global ratio 0.10888 at budget 34) |
| BTM ≥ 30 (project candidate, PROOFS.md) | REPORTED BASELINE; exact verifier re-executed byte-identically (CLAUDE_EXP_002); float reproduction (CLAUDE_EXP_001) |
| CLAUDE_PROOF_001 reduced-factor covering lemma | THEOREM (elementary, draft, unreviewed) |
| CLAUDE_PROOF_002 wing-sign refinement lemma | THEOREM (elementary, draft, unreviewed) |
| CLAUDE_RESULT_001: corner conditioning cannot give OBTM 36 (min fiber 2.2482·F at 35) | EXPERIMENTAL EVIDENCE (float) |
| CLAUDE_RESULT_002: corner conditioning misses BTM 31 by 17.844× | EXPERIMENTAL EVIDENCE (float) |
| OBTM per-axis cost table `K`: (0,3,3,3), (9,6,6,6), (6,7,7,7) | computed (EXP_001), not in repository before |

## 3. Unverified claims / active hypotheses

* CLAUDE_CONJ_001: middle-block half turns on different axes commute in the labeled
  group; explains the 3 BTM depth-2 coincidences (derivation in OPEN_PROBLEMS OP-4).
* Hypothesis H1 (OP-1): relation pruning with group relations of weight ≤ 6 can
  reduce the OBTM covering count at 35 by ≥ 2.26×. **Unmeasured.** Prior evidence is
  weak: visible redundancy at depth 4 is only 0.137%.
* Hypothesis H2 (OP-2): BTM's much larger short-relation density (1.95% visible
  redundancy at depth 4) may give a substantial factor, but 17.8× looks out of reach.
* Discrepancies with the directive's baseline summary are in BASELINE_AUDIT.md §3
  (notably Drive Proof 11 retracts BQTM 77 → 79 and ATM 48 → 49).

## 4. Completed experiments

| ID | What | Artifact |
|---|---|---|
| CLAUDE_EXP_001 | float corner-fiber margins, 7 metrics | `experiments/exp001_margins/`, `results/CLAUDE_EXP_001_*.txt` |
| CLAUDE_EXP_002 | exact rerun of `experiments/verify.sh` | `experiments/exp002_baseline_rerun/`, `results/CLAUDE_EXP_002_baseline_verify.log` |
| CLAUDE_EXP_003 | exact word counts vs reported shells | `experiments/exp003_shallow_redundancy/`, `results/CLAUDE_EXP_003_shallow_redundancy.txt` |

## 5. Failed approaches / counterexamples

* FA_001: corner conditioning for OBTM 36 (`failed-approaches/FA_001_…`).
* FA_002: corner conditioning for BTM 31 (`failed-approaches/FA_002_…`).
No counterexample to any baseline claim was found.

## 6. Remaining verification requirements

* Exact (integer) OBTM table (OP-5) before any OBTM claim.
* Sticker-model check of CLAUDE_CONJ_001 and of Lemma 2 in CLAUDE_PROOF_001.
* Human review of CLAUDE_PROOF_001/002.
* Lean not available; formalization deferred.
* Google Drive: read-only use so far; the CRUD test in `02_CLAUDE` and a copy of
  this checkpoint in `05_CHECKPOINTS` are not done (owner: Drive must not block).

## 7. Blockers

None blocking. Limits: 15 GiB RAM / 4 cores; no Lean, no SAT solver, no sympy,
no `/usr/bin/time`; GitHub MCP server unavailable (use `gh api`).

## 8. Next concrete mathematical steps (in order)

1. EXP_004: labeled-group ball for OBTM (weight ≤ 5, then 6) and BTM (≤ 4, then 5),
   with distinct-element shell counts → group shell ratios. (RESEARCH_PLAN Phase 1.)
2. EXP_005: minimal reducible words + replay certificate.
3. EXP_006: growth rate and weight-35 (OBTM) / weight-30 (BTM) counts of the pruned
   language; decide go/no-go for exact arithmetic.
4. EXP_007: wing-sign split `(u,s)` survey (cheap).
5. EXP_008: exact OBTM integer census.

## 9. Exact continuation commands

```sh
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds.git
cd rubik-4x4-lower-bounds
git fetch origin claude/exciting-meitner-npfw3n
git checkout claude/exciting-meitner-npfw3n
# environment re-audit (record in research/claude-code/ENVIRONMENT.md if different)
nproc; free -g; df -h /; g++ --version | head -1; python3 --version; which lean lake z3 cadical
# reproduce this checkpoint's experiments
cd research/claude-code/experiments/exp001_margins
g++ -O3 -march=native -fopenmp margins.cpp -o /tmp/margins
/tmp/margins OBTM && /tmp/margins BTM      # ~7 s each, ~0.6 GB
cd ../exp003_shallow_redundancy && python3 -I redundancy.py
cd ../../../.. && sh experiments/verify.sh   # ~2.5 min, exact SSTM 33 / BTM 30 integers
```

## 10. Continuation prompt (paste into the new session)

> You are the Claude research branch of the 0xseanlee 4×4×4 God's-number project
> (Phase II). Work on branch `claude/exciting-meitner-npfw3n` of
> `0xseanlee/rubik-4x4-lower-bounds`; never merge into main; never force-push.
> Read `research/claude-code/checkpoints/CLAUDE_CHECKPOINT_001.md`, then
> `OPEN_PROBLEMS.md`, `RESEARCH_PLAN.md`, `PROOF_LEDGER.md` and the two proofs in
> `research/claude-code/proofs/`. The owner's priority override is in force: only
> OBTM (≥ 36 target) and BTM (≥ 31 target) lower bounds. Corner-conditioned counting
> is already shown insufficient (FA_001, FA_002). Start with RESEARCH_PLAN Phase 1:
> implement CLAUDE_EXP_004 (exact labeled-group ball of alternating syllable words
> for OBTM to weight 5–6 and BTM to weight 4–5, exact keys, no hash-only equality),
> measure group shell ratios, then extract minimal reducible words (CLAUDE_PROOF_001)
> and estimate the pruned-language count at OBTM weight 35 and BTM weight 30. Also
> run the cheap wing-sign split survey (CLAUDE_PROOF_002). Keep the status labels
> (THEOREM / COMPUTATIONALLY CERTIFIED / … / FAILED / OPEN), never fabricate output,
> log every run in EXPERIMENT_LOG.md with IDs continuing from CLAUDE_EXP_004, commit
> and push regularly, and save CLAUDE_CHECKPOINT_002 before limits are reached.
> Report progress to the owner in Traditional Chinese.

## 11. Artifact digests (SHA-256, computed at checkpoint time)

See `../CHECKPOINT.md` § Digests (generated by `sha256sum` over every file in
`research/claude-code/` except checkpoint files themselves).
