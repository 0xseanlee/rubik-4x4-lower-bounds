# Supercube BTM ≥ 35, checked by the Lean kernel, without `native_decide`

```lean
theorem Rubik4x4.lower_bound_supercube_BTM_35 :
    ∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s
```

**Status.**
* THEOREM, checked by the Lean 4.37.1 kernel in one environment on 2026-12-28.
* It depends only on `propext`, `Classical.choice` and `Quot.sound`. There is no `sorry`, `admit` or `native_decide`.
* It is not published and not merged into the formal repository.
* The statement uses three new definitions (`LState`, `ReachableL`, `SolvableInL`). A person still has to review them,
  as for SSTM ≥ 33.
* **Novelty is not established.** We found no published value for the 4×4×4 supercube in the block-turn metric. Rokicki's
  2011 n×n×n table could not be read and probably does not cover supercubes. Hoey's 4×4×4 supercube bound is for
  quarter turns of outer blocks. See `experiments/exp028_nxn_corner_class_bounds/README.md`.

## What the statement says

The 4×4×4 **supercube** is the cube with all 24 centre stickers distinguishable. Here every sticker is labelled:
an `LState := Place → Place` gives, for each of the 96 sticker places, the home place of the sticker lying there.
The definitions in `SuperCube.lean` copy those of the released library (`CubeModel`, `Metrics`) word for word, with the
colouring `homeColor` replaced by the identity labelling:

| labelled (`SuperCube.lean`) | coloured (released library) |
|---|---|
| `solvedL := fun i => i` | `solved := homeColor` |
| `actL p s := fun i => s (p.apply i)` | `act p s := fun i => s (p.apply i)` |
| `ReachableL`: from `solvedL` by `actL (layerTurn a l)` | `Reachable`: from `solved` by `act (layerTurn a l)` |
| `IsSolvedL s := ∃ r, InRot r ∧ s = actL r solvedL` | `IsSolved s := ∃ r, InRot r ∧ s = act r solved` |
| `SolvableInL M d s`: some `w` of `≤ d` `M`-valid moves with `IsSolvedL (actL (evalMoves w) s)` | `SolvableIn M d s`: the same with `IsSolved` and `act` |

`Metric.BTM` is the library's block-turn metric: a move turns a contiguous block of layers on one axis by 90°, 180° or
270°, the whole cube excluded, and costs 1. So the theorem says that some reachable supercube position cannot be brought
to a whole-cube rotation of the solved supercube in 34 block turns or fewer. For the ordinary cube, BTM ≥ 30 is
the best known bound (first announced by Lee, first proved completely in Lean by Stanwood) and the true value is open.

## How the proof works

1. **`SuperCube.lean`** (new; 339 lines).
   * `lower_bound_anchored_L` is the labelled counterpart of the library's `lower_bound_anchored`.
   * It builds the same family of `H · 2 · (24!/2)²` anchored states. Wings range over all of S₂₄; centres range over a
     coset of A₂₄, because centre parity equals corner parity.
   * Equal words now give equal labelled states, so the map from states to word ranks is injective. No colour fibre is
     divided out, and the hypothesis becomes `W < H · 2 · (24!/2)²`.
   * Supporting lemmas, each a copy of a library proof: `canonical_of_solvableL_anchored`, `anchored_rot_rigidityL`,
     `inAnchored_reachableL`.
2. **`FanoCoreB.lean`, `SuperOps0..2.lean`** (generated).
   * They hold the Fano-plane corner quotient of the SSTM ≥ 33 proof (`formalization/sstm33`). It has 30 cosets of
     GL(3,2) × 729 twist vectors, with 168 corner states per class.
   * Each count is packed in a slot of 184 bits instead of 160. The total number of BTM words of cost ≤ 34 is about
     2^179.3.
3. **`KernelSuperBTM35.lean`** (generated).
   * The BTM recurrence per axis is `q0 + step (q1 + step (q2 + step q1))`. The block counts are proved by
     `btm_blockCount_vals`: cost 1: 9, 3, 3, 3; cost 2: 6, 12, 13, 12; cost 3: 0, 1, 0, 1, by outer-layer turn.
   * The packed dynamic program runs over 34 steps, and `bSafe_34` checks that no slot overflows.
   * In the target class `qStarF = (28, 0)`, the same class as for SSTM 33, the kernel evaluates
     `W = 26823674900014164399100605000254188194288288581696` words.
   * The 168 corner states of that class come from the SSTM-33 stabiliser chain.
   * The final inequality is `W < 168 · 2 · (24!/2)² = 32336322413919827262937908180849237845606400000000`
     (ratio 0.82952151).

## Checks

| Check | Result |
|---|---|
| Incremental build on top of the SSTM-33 working copy (`logs/build_incremental.log`) | passes: 50 s wall, peak 7.5 GB |
| Build from an empty `.lake/build` (`logs/clean_build.log`, `logs/clean_axiom_audit.log`) | passes: 3 min 29 s on 4 cores, peak 11.7 GB of resident memory. Only released-library modules are rebuilt besides the new files (no SSTM-33 file), so the patch against cc01007 is self-contained. The audit passes again. |
| Whole-closure axiom audit (`AxiomAuditSuperBTM35.lean`, the repository's audit with the new final theorem; `logs/axiom_audit.log`) | passes: 2,543 project constants, 5,599 in the closure, axioms `propext`, `Classical.choice`, `Quot.sound` |
| `W` from separate programs | `generator/fano_exact_btm.py` (big-int DP in the Lean conventions) and `experiments/exp028_nxn_corner_class_bounds/exact_verify_super.py` (EXP_015 sticker model, subgroup `h21870_fano.txt`, start 0152436:0010212) both give 26823674900014164399100605000254188194288288581696 |
| Total number of BTM words of cost ≤ 34 | 938863980431024604533150183934932938017044768820415168 in three programs (EXP_028) |
| BTM block counts | the kernel proves them from the library's `blockCount` by `decide`; they agree with EXP_028's `gens.py`, whose tables are checked against breadth-first search |

## Reproduce

```sh
# in a clone of the formal repository at cc01007 (the released library)
gunzip -c supercube-btm35-owner.patch.gz | git apply
lake build Rubik4x4.KernelSuperBTM35
lake env lean AxiomAuditSuperBTM35.lean
```

The Lean files are generated:
1. `python3 fano_exact_btm.py 6` writes `fano_data.json`;
2. `python3 tower_words.py` writes `tower_words.json`;
3. `python3 gen_ops_super.py <formal repo> <target> 184`;
4. `python3 gen_lean_super.py <target>`.

`SuperCube.lean` is written by hand. Its hperm block is copied from `lower_bound_anchored`. The patch adds seven files
and changes none. The library's glob builds every module, so after the patch a plain `lake build` builds these files too.

## Still to do

1. A person reviews the statement: the definitions in `SuperCube.lean` against the table above.
2. Build on a second machine.
3. Literature check for prior supercube BTM bounds.
4. The owner decides whether and where the formal repository takes the patch. It carries no commit metadata.
