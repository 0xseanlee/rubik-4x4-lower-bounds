# Claude research branch — Rubik Phase II (4×4×4 God's number)

Project owner: 0xseanlee. AI-generated research (Claude Code); not peer reviewed.
Branch: `claude/exciting-meitner-npfw3n`. This directory never modifies files
outside `research/claude-code/`.

**Current scope (owner override, 2026-12-24):** lower bounds for OBTM and BTM.

| Metric | Bound in force | Next target | Gap measured here |
|---|---|---|---|
| OBTM | ≥ 35 (Rokicki 2011) | 36 | covering words at 35 exceed every corner fiber by ≥ 2.2482× |
| BTM | ≥ 30 (project candidate) | 31 | best corner fiber at 30 has 17.844× too many words |

No new bound has been proved by this branch yet. SSQTM ≤ 79 / OBQTM ≤ 82 appears
only as the unverified conjecture CLAUDE_CONJ_002, which is not an upper bound.

## Where to start
* `checkpoints/CLAUDE_CHECKPOINT_002.md`: continuation record and prompt (001 is superseded)
* `verification/CLAUDE_AUDIT_002_errata_dependency_audit.md`: errata E1–E6 and dependency audit
* `CURRENT_STATE.md`, `OPEN_PROBLEMS.md`, `RESEARCH_PLAN.md`
* `PROOF_LEDGER.md`: every claim with its status
* `EXPERIMENT_LOG.md`: every run, with commands, runtimes and outputs
* `BASELINE_AUDIT.md`: definitions, baseline statuses, discrepancies
* `ENVIRONMENT.md`: measured container capabilities
* `proofs/`, `experiments/`, `results/`, `failed-approaches/`
* `certificates/`, `verification/`, `formalization/`, `literature/`: placeholders with status notes
