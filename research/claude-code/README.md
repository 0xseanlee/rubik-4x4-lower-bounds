# Claude research branch — Rubik Phase II (4×4×4 God's number)

Project owner: 0xseanlee. AI-generated research (Claude Code); not peer reviewed.
Branch: `claude/laughing-noether-nt00ft` (continues `claude/exciting-meitner-npfw3n`, PR #1). This directory never modifies files
outside `research/claude-code/`.

**Current scope (owner directive, 2026-12-24):** OBTM ≥ 36 (primary, about 70%) and BTM ≥ 31 (secondary, about 30%).

| Metric | Bound in force | Next target | Gap measured here |
|---|---|---|---|
| OBTM | ≥ 35 (Rokicki 2011) | 36 | exact: best corner fiber 2.2482×; relation-pruned global count 2.0509×; labeled ball ≈ 2·N (extrapolated) |
| BTM | ≥ 30 (project candidate) | 31 | exact: best corner fiber 17.844×; relation-pruned global count 44.769×; labeled ball ≈ 12.5·F in the best fiber (extrapolated) |

No new bound has been proved by this branch yet. SSQTM ≤ 79 / OBQTM ≤ 82 appears
only as the unverified conjecture CLAUDE_CONJ_002, which is not an upper bound.

## Where to start
* `checkpoints/CLAUDE_CHECKPOINT_004.md`: latest continuation record (001–003 are superseded)
* `proofs/CLAUDE_BARRIER_001_counting_barrier.md`: why counting stalls at OBTM 35 / BTM 30
* `verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`: errata E1–E6 and dependency audit
* `CURRENT_STATE.md`, `OPEN_PROBLEMS.md`, `RESEARCH_PLAN.md`
* `PROOF_LEDGER.md`: every claim with its status
* `EXPERIMENT_LOG.md`: every run, with commands, runtimes and outputs
* `BASELINE_AUDIT.md`: definitions, baseline statuses, discrepancies
* `ENVIRONMENT.md`: measured container capabilities
* `proofs/`, `experiments/`, `results/`, `failed-approaches/`
* `certificates/`: relation certificates CLAUDE_CERT_001/002 with a separate checker
* `verification/`, `formalization/`, `literature/`: audit and status notes
