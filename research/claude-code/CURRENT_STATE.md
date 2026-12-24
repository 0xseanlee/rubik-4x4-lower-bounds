# CURRENT_STATE (2026-12-24, at CLAUDE_CHECKPOINT_002)

* Scope: OBTM and BTM lower bounds only (owner override).
* Bounds in force:
  * OBTM ≥ 35 (Rokicki 2011, REPORTED BASELINE).
  * BTM ≥ 30 (project candidate, REPORTED BASELINE; the verifier was re-executed
    with byte-identical output, using the same code).
* The Claude branch has proved **no new bound** yet.
* Done:
  * environment and baseline audits;
  * float margin survey: corner conditioning falls short for OBTM 36 by
    2.2482× and for BTM 31 by 17.844×;
  * exact shallow redundancy table;
  * two elementary lemma drafts;
  * errata and dependency audit CLAUDE_AUDIT_002 (E1–E6), with no dependent
    conclusion changed.
* Synchronization:
  * The branch is pushed and PR #1 is open (not merged).
  * The Drive backups from 13:03Z are preserved.
  * A copy of checkpoint 002 is uploaded to Drive after the rev. 2 push.
* Nothing is running. Next: labeled-group ball enumeration (CLAUDE_EXP_004)
  and the wing-sign survey (EXP_007).
* Full record: `checkpoints/CLAUDE_CHECKPOINT_002.md`.
