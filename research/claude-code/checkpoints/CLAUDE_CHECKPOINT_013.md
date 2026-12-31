# CLAUDE_CHECKPOINT_013 (2026-12-26, Phase VII)

* Base: checkpoint 012. Research commit: this checkpoint's commit.
* **No new lower bound is claimed.** OBTM ≥ 36 and BTM ≥ 31 remain open.

## Checked by the Lean kernel
* Unchanged since checkpoint 011.

## Exact computations
* EXP_025 complete: joint/product between 0.99958 and 1.00192 in five runs. Lowest joint ratio there: 1.878844.
* Heavy classes on intermediate quotients (`heavy_l2.py`): E_u[R²] ≥ 17.9 (centres by axis), 6.3 (coloured centres), 2.0·10¹² (wing
  matchings × coloured centres).
* EXP_026: additive potentials from ≤ 3 wings, one centre colour, or all corners are capped at 26.48 in both metrics.

## Unformalised proofs (elementary, unreviewed)
* BARRIER_005: Theorems 1 to 3 and the heavy-class lemma. §2 corrected: integrality does not bar L² arguments on intermediate
  quotients.
* FA_013: dual bound for additive potentials.

## Statistical evidence (not proofs)
* EXP_022 test 2: ratio 0.4148 ± 0.0024, z = −11.35 against "OBTM diameter ≤ 35".
* EXP_022 test 3, preregistered, second program, new samples: 0.4185 ± 0.0039, z = −6.19. Pooled: 0.4159, z = −12.9.

## Conjectures and heuristics
* CONJ_003, 004 and 005: unchanged, not established.

## Excluded directions
* FA_001 to FA_013. New: additive potentials from small components (FA_013).

## Next
1. OP-1b: a deterministic evaluation of one dense weight. No candidate with feasible cost is known.
2. BTM ≥ 31: state-specific obstructions that are not additive.
