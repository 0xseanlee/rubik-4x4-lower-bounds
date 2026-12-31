# ENVIRONMENT — audited 2026-12-24 (UTC) with actual commands

Session: Claude Code on the web, managed cloud container (ephemeral; anything
not pushed is lost when the container is reclaimed).

| Item | Observed value | Command |
|---|---|---|
| OS / kernel | Linux 6.18.44-fc-v5705, x86_64, Ubuntu 24.04 userland (gcc package tag) | `uname -a` |
| CPU | 4 vCPU, Intel Xeon @ 2.10 GHz (family 6 model 207), KVM; AVX2, AVX-512 (F/DQ/BW/VL/VBMI/VNNI), BMI2, POPCNT, AMX flags | `nproc`, `lscpu` |
| Caches | L2 8 MiB total (2 MiB/core), L3 260 MiB | `lscpu` |
| RAM | 15 GiB total, ~15 GiB free, **no swap** | `free -g` |
| Disk | 60 GiB available on `/` (252 GiB device; per-session allowance) | `df -h` |
| ulimits | stack 8 MiB, open files 20000, no CPU/memory caps | `ulimit -a` |
| C/C++ | gcc/g++ 13.3.0; clang present | `gcc --version`, `which clang` |
| Python | 3.13.18; numpy 2.5.3; **sympy not installed** | `python3 --version` |
| Other toolchains | cargo (Rust), go present | `which cargo go` |
| Lean 4 / Mathlib | **not installed** (`lean`, `lake` not on PATH; no elan) | `which lean lake` |
| SAT/SMT | **none installed** (cadical, kissat, z3, minisat absent) | `which ...` |
| GAP / Sage | not installed | `which gap sage` |
| `/usr/bin/time` | **absent**; peak RSS measured by sampling `/proc/<pid>/status` VmHWM (script in CLAUDE_EXP_001 record) | — |
| Parallelism | OpenMP via `-fopenmp` works (4 threads) | CLAUDE_EXP_001 |
| Network | allowlisted HTTPS proxy (github.com, PyPI, crates, npm, …); arbitrary hosts refused | session policy |
| GitHub | `gh api` (REST) works; repository is public, default branch `main`. The GitHub MCP server failed to connect (proxy 403) | `gh api repos/...` |
| Git | Push allowed only to `claude/exciting-meitner-npfw3n`. The first push attempts (2026-12-24 ~13:00Z) were refused with HTTP 403 (no GitHub App access). After the owner updated permissions, the push succeeded and the remote HEAD was verified as `be0cf12` | `git push`, `git ls-remote` |
| Google Drive | Read works: listing, metadata, content of shared docs. Create works: 3 files uploaded 2026-12-24T13:03Z and re-listed at 15:11Z. Pre-existing files have `canEdit=false`/`canTrash=false`; connector-created files have `canEdit=true`/`canTrash=true`. `update_file` is metadata-only (no content update), so revisions are append-only. Delete is deliberately untested, to preserve backups. No checksum in metadata, so contents are verified by size only (CLAUDE_AUDIT_002) | Drive search/metadata/create |

## Consequences for strategy

* 15 GiB RAM bounds exact enumerations: e.g. a labeled-group ball of ~1.2·10⁸
  states at 24–32 bytes/state plus hash overhead is the practical ceiling.
* Corner-fiber transfer matrices (3,674,160 states) are cheap: ~7 s and
  ~0.6 GB per metric in double precision (CLAUDE_EXP_001); exact multi-limb
  integer versions are ~3× the memory.
* No Lean: formalization work must be deferred or Lean installed (elan from
  GitHub releases is reachable through the allowlist, not yet attempted; the
  repository pins Lean 4.12.0).
* No SAT solver: could be built from source (e.g. CaDiCaL from GitHub) if a
  finite SAT formulation becomes relevant.
