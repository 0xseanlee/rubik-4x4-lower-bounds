# CLAUDE_AUDIT_005 — `lake comparator --paranoid` check of the formal repository against `Statement.lean`

## Outcome

* **Variants A and B: ACCEPTED** ("Your solution is okay!", exit 0). A JSON-report rerun of B records each
  step as `success`, including `compare_statements` and `check_axioms`. Six kernels accepted:
  * Lean paranoid (leanchecker-paranoid);
  * lean4lean;
  * nanoda;
  * con-leche;
  * con-ron;
  * Lean default.
* **Negative control C: REJECTED** (exit 1, "Const does not match between challenge and target
  'PhysicalCube.Statement'"). C is the challenge with one number deliberately changed, `SolvableIn 37` →
  `SolvableIn 38`, in a scratch copy only. So comparator does detect a changed statement.

The intended theorem statement `PhysicalCube/Statement.lean` was **not modified**.

The check was done by an AI system in a cloud container. No human has reviewed it.

**Background.** An external reviewer recommended `lake comparator --paranoid`, as relayed by the owner on
2026-12-25. Comparator establishes that the named theorem of the solution proves *the same statement* as the
challenge file, uses no axiom beyond the permitted list, and passes the kernels. Its own help text says it
"has no way to figure out whether the statements in the challenge file properly correspond to the meaning
intended by their author". The model review in CLAUDE_AUDIT_004 and the formal repository's
`verification/REPORT.md` is still needed for that.

## Versions

| Item | Value |
|---|---|
| Formal repository | `0xseanlee/rubik-4x4-formal-proofs`, tag `v1.0.0` = `cc01007d38a25bcd17e5e2ef69a2253b4773f508` |
| `PhysicalCube/Statement.lean` SHA-256 | `a3549f692a415a10da0717335bcc2e4fdf35b3a7bf78459c10b8db60fbca2051` |
| `PhysicalCube/Proof.lean` SHA-256 | `a09ff0457bfc8a1e64efe18b4cc61ecd66373d3b5a52a97cebd5d1a3760a7df2` |
| Lean | 4.37.1, commit `6be762c4573d467cf3159beda61a8e74cc269a36` (Release, x86_64-unknown-linux-gnu) |
| Lake | 5.0.0-src+6be762c |
| Toolchain archive | `lean-4.37.1-linux.tar.zst`, SHA-256 `dd354d8f12414de3ca9c53290c70c38f4272bd6d6c9b659da24fd3438873bea1` (as in the formal repository's `REPRODUCIBILITY.md`) |
| Checker binaries in the toolchain `bin/` (SHA-256) | leanchecker-paranoid `cbe6b406…e559`, lean4lean `baaec030…ef97`, nanoda_bin `5c34d612…1ffe`, con-leche `4f427da7…4f06`, con-ron `ef724495…d5de`, leanexport `4f522668…bea1` (full sums in `comparator_2026-12-25/toolchain_bin.sha256`) |
| Sandbox | bubblewrap 0.9.0 (Ubuntu package 0.9.0-1ubuntu0.3) |
| OS / kernel | Ubuntu 24.04.5 LTS, Linux 6.18.44 (cloud container, 4 CPUs, 15 GB RAM) |

**Compatibility.** `lake comparator` is part of Lake in this toolchain. `lake comparator --help` documents
`--paranoid` as "also run all external checkers bundled with Lean besides Lean's own kernel:
leanchecker-paranoid, lean4lean, nanoda, con-leche and con-ron". The full help text is in
`comparator_2026-12-25/comparator_help.txt`. The formal repository pins `leanprover/lean4:v4.37.1` and has no
dependencies (`lake-manifest.json` has no packages), so no other toolchain was needed.

## Setup

Comparator's stated requirements, and how each was met:

1. **What the challenge imports is trusted.**
   * Variant A imports `PhysicalCube.Statement`, the file under test.
   * Variant B imports nothing: it is `Statement.lean` verbatim, with the theorem hole added.
2. **The lakefile and manifest are trusted.** Unchanged from `v1.0.0`, except for 4 added lines declaring the
   `Challenge` library (`lakefile.diff`).
3. **Clean build.** Each variant is a fresh `git archive v1.0.0` with no `.lake` directory, checked before
   each run.
4. **bubblewrap.** Installed from the Ubuntu archive. `bwrap --unshare-all` works for the unprivileged user.
5. **Not a privileged user.** Run as uid 1000 (`ubuntu`) with `runuser` and a clean environment
   (`env -i HOME=… PATH=<toolchain>/bin:/usr/bin:/bin`).
   * That account belongs to the image's `sudo` group, but the comparator process itself had no root
     privileges.
6. **Kernel soundness.** With `--paranoid`, all six kernels must accept.
7. **No exploits.** Not checkable. The solution is the project's own published source.

**Variants** (files in `comparator_2026-12-25/`):

| Variant | `Challenge.lean` | Purpose |
|---|---|---|
| A | `import PhysicalCube.Statement` + `theorem lower_bound_38 : Statement := sorry` in `namespace PhysicalCube` | The statement exactly as the project defines it |
| B | `Statement.lean` copied verbatim, plus `theorem lower_bound_38 : Statement := sorry` before `end PhysicalCube` (2 added lines, `diff` in `variantB_challenge.diff`) | Self-contained challenge: nothing from the project is imported or trusted |
| C | Variant B with `¬ SolvableIn 37 s` changed to `¬ SolvableIn 38 s` | **Negative control only**: comparator must reject it. The project's statement is not changed |

`comparator.json` (all variants):

```json
{"challenge_module": "Challenge", "solution_module": "PhysicalCube.Proof",
 "theorem_names": ["PhysicalCube.lower_bound_38"], "definition_names": [],
 "permitted_axioms": ["propext", "Quot.sound", "Classical.choice"]}
```

**Command** (`run.sh` for A and B; `run2.sh`, the same with extra flags passed through, for C and the JSON run), as root:

```
runuser -u ubuntu -- env -i HOME=/home/ubuntu PATH=/opt/lean-verify/lean-4.37.1-linux/bin:/usr/bin:/bin \
  bash -c 'cd /home/ubuntu/cmp/<variant> && /usr/bin/time -v lake comparator --config=comparator.json --paranoid'
```

## Results

| Variant | Start (UTC) | Wall time | Exit | Verdict |
|---|---|---|---|---|
| A | 12:56:25 | 26 min 49 s | 0 | accepted by all six kernels |
| B | 13:23:14 | 28 min 19 s | 0 | accepted by all six kernels (same log lines as A; `Challenge.lean:99:8` is the intended `sorry` hole) |
| D = B again, `--json`, no `--paranoid` (fresh clean copy) | 13:58:13 | 7 min 24 s | 0 | JSON report (`D_json_report.json`): `"sandboxed": true`, `"judgement": "accepted"`; build_challenge, build_solution, export_challenge, export_solution, **compare_statements**, **check_axioms** and the Lean default kernel all `success` |
| C (no `--paranoid`) | 13:53:21 | 4 min 52 s | 1 | **rejected**: `error: Const does not match between challenge and target 'PhysicalCube.Statement'`, after both builds and exports and before any kernel run |

**Log excerpts, variant A** (`A.out`):

```
Building Challenge
✔ [4/8] Built PhysicalCube.Statement
⚠ [6/8] Built Challenge          (warning: declaration uses `sorry`, the intended hole)
Exporting #[…, PhysicalCube.lower_bound_38, propext, Quot.sound, Classical.choice, …] from Challenge
Building PhysicalCube.Proof      (31 jobs)
Running Lean paranoid kernel on solution / Lean paranoid kernel accepts the solution
Running lean4lean kernel on solution / checked 4665 declarations / lean4lean kernel accepts the solution
Running nanoda kernel on solution / nanoda kernel accepts the solution
con-leche: accepted 4668 declarations (--verified) / con-leche kernel accepts the solution
con-ron: accepted 4668 declarations (--verified) / con-ron kernel accepts the solution
Running Lean default kernel on solution / Lean default kernel accepts the solution
Your solution is okay!
```

* The axioms reported in the export are `propext`, `Quot.sound` and `Classical.choice`, all permitted.
* lean4lean took the longest of the checkers. Its slowest declaration was
  `Rubik4x4.lower_bound_anchored_ssqtm`, reported as 477550 ms.
* con-leche's peak RSS was 6.19 GiB.

The full logs are `A.out`, `A.err`, `B.out`, `B.err`, `C.out` and `C.err`, plus the exit files.

## Limitations

* Comparator proves sameness of statements, permitted axioms and kernel acceptance. It does not show that
  `Statement.lean` means "the physical 4×4×4 cube needs ≥ 38 moves in SSQTM". That is the subject of the
  model review (CLAUDE_AUDIT_004).
* The trusted base includes the Lean toolchain binaries, bubblewrap and the container. The checkers run on the
  export that comparator produces ("Exporting … from PhysicalCube.Proof"), so an error in the export step
  could affect all of them.
* The run was in a cloud container. systemd-run resource wrappers were not used. Only `bwrap` sandboxing was
  used, which is comparator's default.
* The lakefile was extended by the `Challenge` library declaration for these runs only. The formal repository
  itself is unchanged.
* One run per variant, on one machine. This is not an independent reproduction on other hardware.
