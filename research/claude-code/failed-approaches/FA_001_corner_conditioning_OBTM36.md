# FA_001 — Corner-conditioned counting does not reach OBTM ≥ 36

Status: FAILED (method insufficient), evidence CLAUDE_EXP_001 (floating point).

* At budget 35, every one of the 3,674,160 anchored corner fibers receives at
  least 2.2482·F alternating-syllable words (minimum at rank 192456); global
  average 2.2571·F. A deficit (< F) is needed in at least one fiber.
* Reason: in OBTM every cost-1 normalized residue turns the positive outer face
  (`K[1][0] = 0`), so the corner component of a random word mixes almost
  perfectly (min/avg = 0.9961 at budget 35). Conditioning gains < 0.4%.
* What survives: the same computation reproduces OBTM ≥ 35 by global counting
  (average 0.10888 at budget 34).
* Do not retry this exact method for OBTM. Combine with relation pruning
  (OPEN_PROBLEMS OP-1) instead.
