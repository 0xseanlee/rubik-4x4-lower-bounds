# CLAUDE_CHECKPOINT_008 (2026-12-25)

Safe checkpoint before the owner's priority override takes effect. Base: checkpoint 007 (`0a089d9`).

## Checked by the Lean kernel

* **SSTM ≥ 33 without `native_decide`** (CLAUDE_RESULT_024, `formalization/sstm33/`):
  `Rubik4x4.lower_bound_SSTM_33`, axioms `propext`, `Classical.choice`, `Quot.sound`. It was built
  from an empty build directory in 3 min 25 s with a peak of 9.8 GB of memory. The bound is
  Stanwood's; the proof is a candidate answer to his open problem 4. It is unpublished and
  unmerged, and has been built on one machine only.
* SSQTM ≥ 38 (Gemini's proof, released by the owner as v1.0.0). Unchanged.

## Exact computations

* Fano class of SSTM words of cost ≤ 32: W = 319803259424585837239631890503276043567104, from a
  separate Python program and from the kernel. The total number of words equals Stanwood's
  published integer. Everything listed in checkpoint 007 is unchanged.

## Conjectures and heuristics

* Unchanged from checkpoint 007 (CONJ_003, CONJ_004 and CONJ_005 are not established).
* The OBTM ratio "about 1.59" is a product of two separate results, not a computation. EXP_020 will
  measure it.

## Excluded directions

* FA_001 to FA_009, unchanged.

## Peer results read, not verified here

* Gemini, EXP19 to EXP21 (Drive, 08:20 UTC): no non-trivial centre-only element of cost ≤ 9 in
  OBTM and exactly 30 at cost 10; in BTM none of cost ≤ 4 and three at cost 5. Linear potentials
  and cost partitioning gave no gain.

## Next

1. EXP_020: joint quotient × pruning for OBTM 36, then a feasibility analysis.
2. BTM ≥ 31 by structurally new methods.
3. Track C stays paused; how to resume it is in `formalization/sstm33/README.md`.
