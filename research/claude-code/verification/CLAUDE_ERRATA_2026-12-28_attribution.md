# Errata of 2026-12-28: attribution of BTM ≥ 30, SSTM ≥ 33 and OBTM ≥ 35; backup numbers

Status: correction of documentation. No mathematical result changes.

## 1. Attribution

Several documents of this branch called BTM ≥ 30 and SSTM ≥ 33 "E. Stanwood's results". That is wrong about priority.

* Stanwood's paper (local clone of `jamf999/rubik-4x4-gods-number-lower-bounds`, commit b585593, `main.tex` l. 182–190) says:
  * "Lee announced both values, obtained by counting over a corner state, in a research note of 17 December 2026 and a preprint
    of 22 December 2026";
  * "Lee's announcement came first, and we claim no priority for the numbers; new are the complete formal proof and the
    analysis of the limits of the method";
  * the values 29, 32 and 35 (plain counting) are in Rokicki's table, and the paper also proves OBTM ≥ 35 in Lean.
* This repository's own `README.md` dates the public research note v0.1 to 17 December 2026 and the preprint v1.0.0 to
  22 December 2026 (Chi-Hsuan Lee).

Correct wording, used from now on:
* BTM ≥ 30 and SSTM ≥ 33: first announced by Lee (this repository, 17 December 2026); first complete Lean proofs by Stanwood
  (BTM ≥ 30 kernel-only; SSTM ≥ 33 with one compiled evaluation). This branch's RESULT_024 proves SSTM ≥ 33 in the kernel without
  `native_decide`.
* OBTM ≥ 35: in Rokicki's table of counting bounds; Lean proof by Stanwood.

Corrected on 2026-12-28: `CURRENT_STATE.md` (theorems in force), `PROOF_LEDGER.md` (RESULT_024), `experiments/exp017_small_corner_cosets/README.md`,
`experiments/exp019_hypothesis_audit/README.md`, `formalization/sstm33/README.md`, `formalization/supercube_btm35/README.md`.

Not changed, on purpose:
* `formalization/sstm33/lean/KernelSSTM33.lean`, docstring line 13 ("The bound itself is E. Stanwood's"). The file is part of the
  owner patch `sstm33-owner.patch.gz` and its hashes are recorded. If the owner applies the patch, that line should read: "The bound
  was first announced by C.-H. Lee (17 December 2026); E. Stanwood gave the first complete Lean proof."
* Checkpoints, the CHANGELOG and earlier Drive backups are historical records and keep their wording.

## 2. Backup numbers in the Discord seminar record

`seminars/2026-12-28_discord_round1/README.md` said the subagent's programs were in the Drive backups 016 and 017. In fact `dc/ob`,
`dc/ob/chk2` and `dc/three` are in backups 017 and 018, and `dc/ss` and `dc/sup` only in backup 018. Corrected in that file.
