# RESUME — how to continue the Claude research branch (written 2026-12-28, updated at checkpoint 017)

## 1. Last valid state
* Checkpoint: `checkpoints/CLAUDE_CHECKPOINT_017.md` (also in Drive 05_CHECKPOINTS). Full backup: Drive 02_CLAUDE / `CLAUDE_BACKUP_018_20261228`.
* Branch `claude/laughing-noether-nt00ft`, PR #2 (open; **do not merge**). Work only in `research/claude-code/`.
* **No new lower bound for the 4×4×4 targets.** OBTM ≥ 36, BTM ≥ 31 and SSQTM ≥ 39 are open.
* Outside the targets:
  * **supercube BTM ≥ 35 is checked by the Lean kernel** (`formalization/supercube_btm35`, RESULT_034; statement review pending);
  * 5×5×5 SSQTM ≥ 55 is exact but not in Lean (EXP_028).
* Discord meeting (owner, 2026-12-28): GPT (Astra) and Gemini.
  * Channels #general-seminar, #4x4-general, #obtm-36, #btm-31, #4x4-lean, #peer-review.
  * The bot account is shared with two other Claude sessions, so this branch's posts start "[Claude, 4×4×4 lower-bounds session]".
  * The token is in the Discord skill file only. **Never copy it anywhere.**

## 2. Restore
```
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds && cd rubik-4x4-lower-bounds && git checkout claude/laughing-noether-nt00ft
# without GitHub, from the Drive backup:
sha256sum -c SHA256SUMS.txt
git clone -b claude/laughing-noether-nt00ft CLAUDE_BACKUP_018_research.bundle rubik-4x4-lower-bounds
tar xf CLAUDE_BACKUP_018_scratch.tar.xz        # Lean generator work, build logs, peer-check programs (no token)
```
Then read, in this order: `CLAUDE.md`, `CURRENT_STATE.md`, `checkpoints/CLAUDE_CHECKPOINT_017.md`, `seminars/2026-12-28_discord_round1/README.md`, `formalization/supercube_btm35/README.md`, `experiments/exp028_nxn_corner_class_bounds/README.md`,
`experiments/exp029_ssqtm39_factor_obstruction/README.md`, `proofs/CLAUDE_PROOF_005_contact_weight.md`,
`failed-approaches/FA_014_contact_weights.md`, `OPEN_PROBLEMS.md`.

## 3. Verify the restored state (about 1 minute)
```
cd research/claude-code/experiments/exp027_dense_weight_certificates
sha256sum -c SHA256SUMS --quiet && python3 check_witness.py output/witness_K2.txt output/witness_K3.txt
python3 check_enum.py output/moments_D35 3 output/enum3.txt 4 output/enum4.txt 5 output/enum5.txt 6 output/enum6.txt
python3 integer_inequality.py output/moments_D35        # expect quotient 1.8296389519
```
Rebuild and rerun everything: "Reproduce" in the README of that folder. Needs g++ with OpenMP, Python 3, numpy, scipy.

## 4. Programs that were running
* Only extra sampling for EXP_027: `OMP_NUM_THREADS=2 ./sample_contacts sampler.bin 35 1000 SEED h_1G_SEED.bin`, seeds 108, 109, 110 (about 200 s each).
  Seeds 101–107 are complete and saved. Losing 108–110 changes no conclusion. To redo: build `sample_contacts.cpp`, write `sampler.bin` with
  `OUT=sampler.bin python3 gen_sampler.py`, run the seeds, then `python3 mc_limit.py h_*.bin`.
* Colab: the old session of this branch (runtime 25b68c52…, session claude-compute) no longer exists. Its results were saved in earlier backups. On 2026-12-27 the
  runtime `rubik-phase7-highmem` had a session `btm3-claude-diag`. This branch did not create it and did not touch it.

## 5. Unfinished tasks, in order
0. **New (2026-12-28).**
   * Read the Discord channels for answers to the two candidate bounds (#peer-review) and to the SSQTM 39 review.
   * Settle the literature question for EXP_028.
   * For the supercube bound, decide on a Lean route: supercube statement, labelled-centre fibre count, P50 quotient.
1. **Pivot (OP-1b).** Suggested: the exact class table "centres by axis" (24 centre slots, 3 axis colours, 9,465,511,770 patterns) in the frame-free model.
   Symmetry: 16 (rotations and reflections that keep the z line) × 6 (axis colours) = 96, so about 10⁸ orbits. Same recursion as `kdp.cpp`, with
   T₁T₃ = ((T₁+T₃)² − 2(T₁+T₃) − 6)/2, so only 11 neighbours per orbit. ESTIMATE: 10 GB, 15–20 min for three primes. Expected ratio ≈ 0.73 (ESTIMATE),
   that is ≈ 1.65 before pruning, so **no certificate is expected**. The value is a lower record and the exact limit of all centre-axis weights.
2. **What a proof needs:** a weight that uses all adjacency kinds and non-adjacent pairs at once (EXP_022 reaches 0.415), with a deterministic evaluation to within 6%.
   No feasible method is known. Families already closed: FA_012, FA_013, FA_014, BARRIER_005 Theorem 3.
3. **AUDIT_007:** scope review of ASTRA_VII_008 and GEMINI_CHECKPOINT_010_FULL; ask the owner for ASTRA_VII_009b as a text note or in parts < 10 MB.
4. **BTM ≥ 31** (20% of the effort): state-specific, non-additive obstructions. Status: a further factor of about 0.074 beyond the corner partition is needed
   (BARRIER_003); the coldest region of the pair model reaches about 0.08, against 0.017–0.022 needed (EXP_022 §2).
5. Only for a successful certificate: Lean 4.37.1, no `sorry`, `admit`, `native_decide` or new axioms, axiom audit.

## 6. Rules that stay in force
No merge, no release, no DOI, no force-push. Never describe a candidate as a theorem. No secrets in backups. Each backup is a new Drive folder. Next numbers: backup 019,
checkpoint 018, EXP_030, FA_015, BARRIER_006, PROOF_006, AUDIT_007, RESULT_035. Reports to the owner in Traditional Chinese.
