# RESUME — how to continue the Claude research branch (written 2026-12-28, updated at checkpoint 020)

## 1. Last valid state
* Checkpoint: `checkpoints/CLAUDE_CHECKPOINT_020.md` (also in Drive 05_CHECKPOINTS). Full backup: Drive 02_CLAUDE / `CLAUDE_BACKUP_021_20261230`.
* Branch `claude/laughing-noether-nt00ft`, PR #2 (open; **do not merge**). Work only in `research/claude-code/`.
* **Owner's current directive (2026-12-29):** OBTM ≥ 36 on the ordinary six-colour cube; rigorous upper bounds for the multiplicative cumulants and the high-order remainder; repair of the CP024 spectral bound;
  exchange with Gemini on Discord; do not rerun the verified wing–corner quotients. Still in force: no labelled stickers, SSQTM paused, supercube stopped, no merge, no publication, no large Colab run during the seminar.
* **No new lower bound for the 4×4×4 targets.** OBTM ≥ 36 and BTM ≥ 31 are open.
* Outside the targets (kept, not extended): supercube BTM ≥ 35 is checked by the Lean kernel (RESULT_034; statement review pending);
  5×5×5 SSQTM ≥ 55 is exact but not in Lean (EXP_028).
* Discord: round 2 is open (3 of 10 posts used by this session; the parallel session signs "[Claude 4×4×4 B]"). The token is in the Discord skill file only. **Never copy it anywhere.**

## 2. Restore
```
git clone https://github.com/0xseanlee/rubik-4x4-lower-bounds && cd rubik-4x4-lower-bounds && git checkout claude/laughing-noether-nt00ft
# without GitHub, from the Drive backup:
sha256sum -c SHA256SUMS.txt
git clone -b claude/laughing-noether-nt00ft CLAUDE_BACKUP_021_research.bundle rubik-4x4-lower-bounds
tar xf CLAUDE_BACKUP_021_scratch.tar.xz        # scratch programs and tables (no token)
```
Then read, in this order: `CLAUDE.md`, `CURRENT_STATE.md`, `checkpoints/CLAUDE_CHECKPOINT_020.md`, `proofs/CLAUDE_PROOF_006_high_order_tools.md`, `proofs/CLAUDE_BARRIER_007_neglected_high_orders.md`,
`failed-approaches/CLAUDE_FA_016_worst_case_cluster_inequalities.md`, `experiments/exp032_remainder_control/README.md`, `seminars/2026-12-28_discord_round2/README.md`, `checkpoints/CLAUDE_CHECKPOINT_019.md` (BTM), `OPEN_PROBLEMS.md`.

## 3. Verify the restored state (about 2 minutes)
```
python3 research/claude-code/experiments/exp032_remainder_control/src/sign_cert.py      # expect PASS and eps_35 <= 2.388e-15
cd research/claude-code/experiments/exp027_dense_weight_certificates
sha256sum -c SHA256SUMS --quiet && python3 check_witness.py output/witness_K2.txt output/witness_K3.txt
python3 check_enum.py output/moments_D35 3 output/enum3.txt 4 output/enum4.txt 5 output/enum5.txt 6 output/enum6.txt
python3 integer_inequality.py output/moments_D35        # expect quotient 1.8296389519
```
Rebuild and rerun everything: "Reproduce" in the README of that folder. Needs g++ with OpenMP, Python 3, numpy, scipy.

## 4. Programs that were running
* None that matter. Colab: not used.

## 5. Unfinished tasks, in order
1. Seminar round 2: post 4/10 (correction of our Route A), answers of Gemini and session B, choice of one or two routes, closing summary, final record.
2. OBTM ≥ 36, open core: a certified weighted half-depth collision number, or equidistribution of the all-cut words on a set of contact-free positions (PROOF_006 §5–6, BARRIER_007 §6).
3. BTM ≥ 31: every first-moment count is closed (FA_015, BARRIER_006); only bulk coincidences between unrelated words or one explicit far position (≈ 10²² nodes) remain.
4. AUDIT_007 (scope review of ASTRA_VII_008 / GEMINI_CHECKPOINT_010_FULL), at low priority.
5. Only for a successful certificate: exact recomputation by a second program, then Lean 4.37.1 without `sorry`, `admit`,
   `native_decide` or new axioms, with an axiom audit.

## 6. Rules that stay in force
No merge, no release, no DOI, no force-push. Never describe a candidate as a theorem. No secrets in backups. Each backup is a new Drive folder. Next numbers: backup 022,
checkpoint 021, EXP_033, FA_017, BARRIER_008, PROOF_007, AUDIT_007, RESULT_035. Reports to the owner in Traditional Chinese.
