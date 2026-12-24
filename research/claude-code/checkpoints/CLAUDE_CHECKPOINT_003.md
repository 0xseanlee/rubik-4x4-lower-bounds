# CLAUDE_CHECKPOINT_003 — EXP_004 to EXP_007 done; both planned methods failed (2026-12-24 UTC)

Supersedes CLAUDE_CHECKPOINT_002, which is kept unchanged.

## 1. Migration integrity

* Source commit `a83cadb5fcedc1addb6d60f7f44037a54914f0c4` (CLAUDE_CHECKPOINT_002)
  was found on `claude/exciting-meitner-npfw3n`, the head of PR #1.
* This session's managed branch `claude/laughing-noether-nt00ft` started at `main`
  (`c905536`) and was fast-forwarded to `a83cadb`. No rebase, no force-push.
* The old branch and PR #1 were not modified.

## 2. Outcome

**No new lower bound.** OBTM stays at 35 (REPORTED BASELINE) and BTM at 30
(project candidate).

| Method | OBTM words ≤ 35 (need < 1) | BTM words ≤ 30 (need < 1) | Arithmetic |
|---|---:|---:|---|
| all alternating words, global / N | 2.25711425 | 59.25537994 | exact |
| best corner fiber / F | 2.24820399 | 17.84381166 | exact |
| best corner × wing-sign half-fiber / (F/2) | 2.24820399 | 17.84381166 | exact |
| relation-pruned words, global / N | 2.050926 (weight ≤ 6) | 44.768965 (weight ≤ 5) | exact |

* The float gap figures of EXP_001 are confirmed by exact integers.
* CLAUDE_CONJ_001 is certified. BTM ≥ 30's finite computation was reproduced
  exactly by separately written code. Human review is still missing.
* Not computed: the relation-pruned count inside the best BTM corner fiber. The
  ≈ 13·F figure in FA_005 assumes uniform pruning and is heuristic.
* That longer relations also fail is a conjecture (CLAUDE_CONJ_003, CONJ_004),
  extrapolated from weights ≤ 7 (OBTM) and ≤ 6 (BTM).

## 3. Corrections made during this session

* A draft of FA_004/FA_005 said a relation density ρ lowers the growth rate by about
  ρ. The computed rows show about ρ/2. The next-weight estimates were corrected
  (OBTM ≈ 2.02, BTM ≈ 43) before the first commit.
* A draft of FA_005 explained why pruning would help the best BTM fiber least. That
  was never measured and was removed.
* The pruned counts were first long double. They are now exact.

## 4. Artifacts

* Experiments: `experiments/exp004_labeled_ball/`, `exp006_pruned_growth/`,
  `exp007_wing_sign_exact/` (each with a README and commands).
* Results: `results/CLAUDE_EXP_004_*`, `CLAUDE_EXP_006_*`, `CLAUDE_EXP_007_*`.
* Certificates: `certificates/CLAUDE_CERT_001*`, `CLAUDE_CERT_002*` (667,017 lines).
* Failed approaches: FA_003, FA_004, FA_005.
* Ledger, log and open problems are updated.

## 5. Remaining verification gaps

1. Completeness of the relation lists and the deepest shells (OBTM 5–6, BTM 5) rest
   on one C++ enumeration.
2. The OBTM 35 and BTM 30 per-fiber minima come from one exact implementation; the
   float EXP_001 agrees to its printed digits.
3. No human review of CLAUDE_PROOF_001/002. No Lean.

## 6. Next steps

1. Owner decision: continue on OBTM 36, or redirect (OPEN_PROBLEMS OP-1).
2. If continuing: colour-conditional centre relations. BTM looks more promising than
   OBTM, because visible/group is 0.98968 at BTM weight 5 against 0.99953 at OBTM
   weight 6. No covering lemma for this exists yet; it must be proved first.
3. Optional: a second enumeration for gap 1.

## 7. Continuation

```sh
git fetch origin claude/laughing-noether-nt00ft
git checkout claude/laughing-noether-nt00ft
git merge-base --is-ancestor a83cadb5fcedc1addb6d60f7f44037a54914f0c4 HEAD && echo ok
```

Read this file, then `OPEN_PROBLEMS.md`, `PROOF_LEDGER.md` and FA_003 to FA_005. Do
not rerun EXP_001 to EXP_007. The next free experiment ID is CLAUDE_EXP_009 (EXP_008
was folded into EXP_007). Google Drive was not used in this session.
