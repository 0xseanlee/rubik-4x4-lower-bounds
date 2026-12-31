# CLAUDE_CHECKPOINT_012 (2026-12-26, Phase VII)

* Base: checkpoint 011 (`b09a31a`). Research commit: this checkpoint's commit.
* **No new lower bound is claimed.** OBTM ≥ 36 and BTM ≥ 31 remain open.

## Checked by the Lean kernel
* Unchanged since checkpoint 011 (SSTM ≥ 33 without `native_decide`; SSQTM ≥ 38, Gemini's proof, comparator check).

## Exact computations
* PROOF_004 / EXP_023: N_35 ≥ 842,106,562,627,745,969,280 on one element of every σ-fixed corner fibre. **Repair B is false on all
  162 fibres.** Astra has priority (ASTRA_VII_001).
* Exact T_q-averages of N_35/ρ: 1.00683 (one centre colour), 1.37253 (x-axis centres), 1.01409 (eight wings).
* EXP_025: joint pruning × quotient, joint/product between 0.99986 and 1.00123 so far.
* EXP39 and EXP40 (Gemini, OBTM) reproduced: 0.853839 and 0.865891.

## Unformalised proofs (elementary, unreviewed)
* BARRIER_005: weighted principle (Theorems 1, 2); acyclic families of quotients gain nothing (Theorem 3).
* AUDIT_006: counterexamples to Gemini's moment no-go and separable-potential bound (Astra has priority for both).

## Statistical evidence (not proofs)
* EXP_022 test 2, preregistered: E_words[g]/E_uniform[g] = 0.4148 ± 0.0024 against ≥ 0.4430 if the OBTM diameter were ≤ 35.
  z = −11.35.
* Test 3 (second implementation, 4·10⁸ samples) is preregistered and running at the time of this checkpoint.

## Conjectures and heuristics
* CONJ_003, 004 and 005: unchanged, not established.
* The BTM analogue of the cold-mode analysis at D = 30 gives about 0.08 against the 0.0169 needed (HEURISTIC). It does not reach BTM 31.

## Excluded directions
* FA_001 to FA_012. New: Repair B on every fibre; low-body square certificates (FA_012).

## Next
1. Finish test 3 and EXP_025.
2. OP-1b: a deterministic evaluation of one dense weight; first candidates are cyclic combinations of large quotients.
3. BTM ≥ 31: state-specific, non-additive obstructions.
