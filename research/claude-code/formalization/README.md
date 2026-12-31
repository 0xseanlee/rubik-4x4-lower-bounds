# formalization/
Lean 4 / Mathlib are not installed in this container (see ../ENVIRONMENT.md).
No Lean work done by the Claude branch. Candidate targets: CLAUDE_PROOF_001
(word-order lemma, purely combinatorial) and CLAUDE_PROOF_002 (sign counting).

## Update 2026-12-25 (CLAUDE_CHECKPOINT_006)

Lean is installed in the session that verified the SSQTM ≥ 38 proof (formal repository,
`Rubik4x4/`). The Claude branch has still written no Lean proof of its own.

**Candidate: SSTM ≥ 33 in the kernel without `native_decide` (Stanwood's open problem 4).**
EXP_017 found a corner quotient with 21,870 classes that certifies SSTM ≥ 33 (exact integers,
ratio 0.94499544). Its classes are a Fano structure (30 choices) times the 3⁶ twist codes.
That is the same shape as the quotients that are already evaluated in the kernel:

* Stanwood's BTM proof uses 21 patterns × 729 twist codes. It cannot be reused: his repository
  has no licence file.
* The formal repository's SSQTM proof uses `Fin 7 × Fin 729` with the packed-`Nat` library
  `Rubik4x4/PackedNat.lean` (Apache-2.0).

Plan, not started:

1. Generate the 30 Fano structures and the action of the three corner generators on them.
2. Replace `Fin 7` by `Fin 30` in a copy of the `Q5103` files.
3. Switch the metric to SSTM, with budget 32 and the 3⁶ twist steps unchanged.
4. Supply the fibre: the 168 elements of the coset, each as a product of turns.
5. Re-prove the no-overflow bound for SSTM growth. The slot width may need to rise from 160 bits.

**Alternative.** The smallest certificate has 8,505 = 105 × 81 classes. Its twist subgroup has order
9, so the twist codes must be reduced modulo it, and the packing needs more work. The table would
be about 2.6 times smaller than the Fano one.

For the Fano quotient the expected kernel work is about 4.3 times that of the SSQTM proof. Smaller BTM quotients
(2,520 classes) would also shrink the kernel proof of BTM ≥ 30.

This is formalisation of known bounds (owner's 10% share). It must not displace the work on new
bounds.

## Update 2026-12-25 (CLAUDE_CHECKPOINT_008)

The plan above was carried out. `sstm33/` holds the Lean proof of SSTM ≥ 33, its generators, build
logs and a patch for the owner. The statements "has still written no Lean proof" and "not started"
above describe the state at checkpoint 006. The work is paused by the owner's order.

## Update 2026-12-28 (supercube BTM ≥ 35)

`supercube_btm35/`: kernel-checked proof of `∃ s : LState, ReachableL s ∧ ¬ SolvableInL Metric.BTM 34 s`.
This is the 4×4×4 supercube (all stickers labelled) in the block-turn metric. It is new in Lean.
* **Status:** THEOREM in one environment. The statement definitions still need a person's review, and the novelty of
  the bound is not established. See its README.
* **Method:** it reuses the Fano quotient and packed operations of `sstm33/`, with 184-bit slots and BTM counts, and
  adds a labelled master theorem `lower_bound_anchored_L` in `SuperCube.lean`.
