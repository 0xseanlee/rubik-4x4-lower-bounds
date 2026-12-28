# RESUME — how to continue the Claude research branch (written 2026-12-28, updated at checkpoint 018)

## 1. Last valid state
* Checkpoint: `checkpoints/CLAUDE_CHECKPOINT_018.md` (also in Drive 05_CHECKPOINTS). Full backup: Drive 02_CLAUDE / `CLAUDE_BACKUP_019_20261228`.
* Branch `claude/laughing-noether-nt00ft`, PR #2 (open; **do not merge**). Work only in `research/claude-code/`.
* **Owner's current directive (2026-12-28):** only BTM ≥ 31 on the ordinary six-colour cube; first the joint exact counts of corners,
  wings and same-coloured centres; no labelled stickers; Gemini does OBTM ≥ 36; SSQTM paused; supercube stopped (keep ≥ 35);
  no merge, no publication.
* **No new lower bound for the 4×4×4 targets.** BTM ≥ 31 is open. EXP_030 / FA_015: the joint classes that can be counted gain far
  too little (corner × one wing: 16.8535 words per position; 0.056 of 17.84 would be needed).
* Outside the targets (kept, not extended): supercube BTM ≥ 35 is checked by the Lean kernel (RESULT_034; statement review pending);
  5×5×5 SSQTM ≥ 55 is exact but not in Lean (EXP_028).
* Discord: round 1 is closed (10 of 10 posts). The token is in the Discord skill file only. **Never copy it anywhere.**

## 2. Restore
```
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds && cd rubik-4x4-lower-bounds && git checkout claude/laughing-noether-nt00ft
# without GitHub, from the Drive backup:
sha256sum -c SHA256SUMS.txt
git clone -b claude/laughing-noether-nt00ft CLAUDE_BACKUP_019_research.bundle rubik-4x4-lower-bounds
tar xf CLAUDE_BACKUP_019_scratch.tar.xz        # scratch programs and tables (no token)
```
Then read, in this order: `CLAUDE.md`, `CURRENT_STATE.md`, `checkpoints/CLAUDE_CHECKPOINT_018.md`, `experiments/exp030_btm31_joint_counts/README.md`,
`failed-approaches/FA_015_joint_corner_wing_centre_counts.md`, `seminars/2026-12-28_discord_round1/README.md`, `formalization/supercube_btm35/README.md`, `experiments/exp028_nxn_corner_class_bounds/README.md`,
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
* None. The fresh second build of RESULT_034 (`c18/rebuild.sh` in the scratchpad) was stopped at the owner's redirect.
* Colab: not used. The old session of this branch no longer exists.

## 5. Unfinished tasks, in order (BTM ≥ 31 only)
1. **Decide the next BTM ≥ 31 route with the owner's directive in mind.** Joint counting classes are measured (EXP_030); none is
   close. Options, each to be estimated before any large run:
   * an explicit far position with a proof of its distance: pick the coldest corner state and wing/centre patterns that are cold in
     the pair model, then estimate the IDA* tree size with the best admissible bounds (exact corner distance, wing and centre
     pattern databases). FA_007 found ≥ 1.7·10³⁰ nodes with corner bounds alone;
   * exact counting with a stronger reduction of the words (long relations specific to block turns), jointly with the corner state.
     CONJ_004 expects relation pruning alone to fail;
   * exact integer recomputation of the corner × wing minimum, only if a document needs the exact value.
2. AUDIT_007 (scope review of ASTRA_VII_008 / GEMINI_CHECKPOINT_010_FULL), at low priority.
3. Only for a successful certificate: exact recomputation by a second program, then Lean 4.37.1 without `sorry`, `admit`,
   `native_decide` or new axioms, with an axiom audit.

## 6. Rules that stay in force
No merge, no release, no DOI, no force-push. Never describe a candidate as a theorem. No secrets in backups. Each backup is a new Drive folder. Next numbers: backup 020,
checkpoint 019, EXP_031, FA_016, BARRIER_006, PROOF_006, AUDIT_007, RESULT_035. Reports to the owner in Traditional Chinese.
