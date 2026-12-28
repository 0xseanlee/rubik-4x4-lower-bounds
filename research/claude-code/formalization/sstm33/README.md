# SSTM ≥ 33 checked by the Lean kernel, without `native_decide`

```lean
theorem Rubik4x4.lower_bound_SSTM_33 :
    ∃ s : CubeState, Reachable s ∧ ¬ SolvableIn Metric.SSTM 32 s
```

**Status.** THEOREM, checked by the Lean 4.37.1 kernel in one environment (2026-12-25). It depends
only on `propext`, `Classical.choice` and `Quot.sound`. There is no `sorry`, `admit` or
`native_decide`. It is not published, not merged and not yet built on a second machine.

**This is not a new bound.** SSTM ≥ 33 was first announced by Lee (this repository, 17 December 2026); E. Stanwood gave
the first complete formal proof (attribution corrected 2026-12-28). Open problem 4 of his paper reads
"Prove D_SSTM ≥ 33 in Lean without `native_decide`" (main.tex l. 1617; the metric is defined at
l. 128). The theorem above is a candidate answer. Whether it settles the problem is for a human
reviewer to say.

**Paused** by the owner's order of 2026-12-25 in favour of OBTM ≥ 36 and BTM ≥ 31.

## How the proof works

1. `FanoCore.lean`: the corner quotient `Fin 30 × Fin 729` (21,870 classes of 168 states). A state's
   class is its twist vector together with the Fano plane that its corner permutation pulls back.
   The 30 planes and their transitions are tables; `projF_step` proves that every axis block acts
   on classes as tabulated.
2. `SSTM33Ops0..2.lean`: the twist steps on vectors packed into one `Nat`, 160 bits per slot. They
   reuse the index maps of the released `Q5103Ops0..2.lean`.
3. `KernelSSTM33.lean`:
   * the recurrence for words of SSTM cost ≤ 32, with its invariant and a no-overflow check;
   * the kernel evaluation of the target class,
     `W = 319803259424585837239631890503276043567104` words;
   * the 168 corner states of that class, as products of a 7 × 6 × 4 stabiliser chain and one base word;
   * the inequality `W · 12 · 24⁵ < 168 · 2 · (24!/2)²` (ratio 0.94499544).
4. The conclusion uses `exists_rank_dpTotal` and `lower_bound_anchored` from the released library.

## Checks

| Check | Result |
|---|---|
| Build from an empty `.lake/build` | passes; 3 min 25 s on 4 cores, peak 9.8 GB of resident memory |
| Audit of the whole constant closure (`AxiomAuditSSTM33.lean`, adapted from the repository's own audit) | passes: 5,565 constants, three standard axioms |
| `W` from a separate exact Python program (`fano_exact.py`) | equal |
| Total number of words of cost ≤ 32 from that program | 12746050457524172228575470938111456643646540480, equal to Stanwood's main.tex l. 1647 |
| SSTM block costs against a brute-force minimum over whole-axis rotations | equal for all 64 blocks |
| Metric definition | a move turns one layer by 90°, 180° or 270° and costs 1, as in Stanwood l. 128 |

The statement uses only definitions of the released library (`CubeState`, `Reachable`,
`SolvableIn`, `Metric.SSTM`), which were audited for the SSQTM theorem. A separate review of this
statement by a person is still to be done. `PhysicalCube/Statement.lean` has no SSTM counterpart yet.

## Reproduce

```sh
# in a clone of the formal repository at cc01007
gunzip -c sstm33-owner.patch.gz | git apply
lake build Rubik4x4.KernelSSTM33          # needs about 10 GB of memory
lake env lean AxiomAuditSSTM33.lean
```

The library's glob builds every module, so after the patch a plain `lake build` needs this memory
too. The Lean files are generated: `gen_ops.py <formal repo> <target> 160`, then
`gen_lean.py <target>`, both run in `generator/`. `SHA256SUMS` lists the files that were checked.

## To resume

1. Build on a second machine.
2. Add a self-contained SSTM statement next to `PhysicalCube/Statement.lean`.
3. Independent human review of the statement and of the wording of problem 4.
4. The owner applies the patch to the formal repository; it carries no commit metadata.
