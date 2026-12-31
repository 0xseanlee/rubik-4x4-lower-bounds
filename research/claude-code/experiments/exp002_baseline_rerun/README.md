# CLAUDE_EXP_002 — exact rerun of the repository's SSTM 33 / BTM 30 verifier

Command (repository root): `sh experiments/verify.sh` (wrapped in bash `time`).
Builds `experiments/census.cpp` and `experiments/independent/meet.cpp` with
`g++ -std=c++17 -Wall -Wextra -O3` (g++ 13.3.0, assertions on), runs the forward
census and the bidirectional split check, `diff -u`s all three outputs against
`experiments/results/{census,meet,extra}.txt`, then runs `experiments/compare.py`.

Outcome (log: `../../results/CLAUDE_EXP_002_baseline_verify.log`):
no diff output (byte-identical), compare.py printed the two target lines,
exit status 0, wall 2m37.1s (user 2m34.6s), 2026-12-24T12:55:29Z–12:58:06Z.
Peak memory not measured (`/usr/bin/time` absent).

Status: REPORTED BASELINE, re-executed. It reran the project's own code in a
new environment and confirms determinism and the recorded integers. It does not
confirm the mathematical reduction and is **not** an independent reproduction.
Rev. 1 of this file said “INDEPENDENTLY REPRODUCED … in the sense of
re-execution”; the label was overstated (CLAUDE_AUDIT_002 E3).

SHA-256 of the inputs at rerun time:
```
5e769422aa0891034c31bd57d3f1f6d1c652ac8c0dbde9d0ff95319523b65d87  experiments/census.cpp
397f818cd02f9ae99d18fb92f0a4164a36e45a7d114e7d7027f4c7901b96b2b5  experiments/independent/meet.cpp
33c1d2616e6b89297b8766b27829f11252c9720dfc53954a5f5edead63d40068  experiments/results/census.txt
54007949c53b1fb8c79a417137894d824e2cd0b8309e835eff952dd1621afc48  experiments/results/meet.txt
9e5e927d4e1545119a1d6eeec9baeacb4041f9b9a82d02103c67eeaa378a1913  experiments/results/extra.txt
```
