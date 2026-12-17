# Independent audit — 2026-12-17

Research coordinator: 0xseanlee. Independent computational review performed using ChatGPT; not a human peer review. Original research snapshot: 5c35c32bfca86f1438a2c44e42d86754cb796212. This is a public snapshot of the core lower-bound audit.

## Candidate results
For ordinary six-color 4x4x4 positions modulo proper whole-cube rotations, counting 90, 180, and 270 degree permitted turns as one move:
- SSTM (a single layer): maximum solving distance >= 33.
- BTM (any nonempty proper contiguous block): maximum solving distance >= 30.

The method follows Dan Hoey's 1982 quotient-conditioned counting proposal; historical priority for these numerical improvements remains to be established. See the original LITERATURE.md, DEFINITIONS.md and PROOFS.md.

## Independent numerical reproduction
There are 7! * 3^6 = 3,674,160 anchored corner configurations. For the target corner configuration in PROOFS.md (rank 123080 in the original encoding, rank 123187 in the independent twist encoding), the population per fiber is (24!)^2/(4!)^6 = 2014391545704297545527166474649600000000, using the cited legality theorem.

| Metric | Budget | Independently reproduced canonical-word count | Positive deficit |
|---|---:|---:|---:|
| SSTM | 32 | 1406866057621413458019483009344840466432 | 607525488082884087507683465304759533568 |
| BTM | 29 | 1007574467656414230685562627103782860668 | 1006817078047883314841603847545817139332 |

These agree exactly with the original census and split checker. independent_corner.cpp implements separate permutation and twist transitions and a cumulative corner-conditioned recurrence.

## Shallow complete-state audit
shallow_audit.cpp constructs all 96 facelets geometrically, the 24 proper rotations, and all allowed generators (including inner slices). It normalizes every generator by restoring the anchor pose, then performs ordinary breadth-first search on exact visible color states, without axis-word pruning. It also builds single-axis letters by BFS on full sticker permutations and independently enumerates all alternating-axis words of budget <=4. The sparse comparison DP adapts the original census transition and kernel, intentionally serving as the reference rather than a wholly independent implementation.

| Budget | SSTM unique states | SSTM words | BTM unique states | BTM words |
|---:|---:|---:|---:|---:|
| 0 | 1 | 1 | 1 | 1 |
| 1 | 37 | 37 | 55 | 55 |
| 2 | 1036 | 1036 | 2125 | 2128 |
| 3 | 28222 | 28270 | 80774 | 81406 |
| 4 | 766318 | 772228 | 3054063 | 3113908 |

Both metrics: zero full-state minimum-distance discrepancies; zero canonical-word/DP bucket discrepancies; zero buckets with more actual states than DP words. At budget 4, each metric has 2232 nonempty corner buckets. The solved-corner bucket includes 64486 SSTM and 246820 BTM actual states, below the corresponding DP counts of 65980 and 265132. Full-state equality uses the complete 96-byte color array, not hash equality alone.

## Why the proof can extend beyond depth four
The finite test is a regression check, not an induction proof. For any anchored state, a physical generator followed by the unique proper rotation restoring the anchor has exactly the same action as a normalized layer residue on its axis. The rotation cancels the exponent of the anchor layer. The generator set is closed under conjugation by proper rotations, so every edge in the quotient can be represented this way, regardless of path length. Appending a normalized move to an alternating-axis word either appends a new syllable or adds to its final residue. If the residue becomes zero, delete it. The cost is at most the previous cost plus one by the triangle inequality for single-axis word length. This is an induction on the number of moves, and it includes nonzero residues with zero corner power. Hence the word count is an upper bound on distinct reachable visible states in each corner fiber, not necessarily equal to it. Strict deficits imply the stated existential lower bounds.

## Reproduction
From this folder, compile with assertions enabled (do not use -DNDEBUG):
```sh
g++ -std=c++17 -O3 -fopenmp independent_corner.cpp -o corner
OMP_NUM_THREADS=2 ./corner
g++ -std=c++17 -O3 shallow_audit.cpp -o shallow_audit
mkdir -p /mnt/data/rubik_audit
./shallow_audit
```
The shallow program writes CSV output to /mnt/data/rubik_audit; adapt that literal output directory if needed. The large corner calculation requires approximately 1.1 GB for its main arrays, plus overhead. Logs in this directory record the prior independent runs; they are not claimed to be a fresh rerun on upload.

## Scope and status
Independent AI-assisted computational reproduction and mathematical review of the two core candidate bounds. Remaining checks include external human review, complete end-to-end formalization of physical move laws and legality, and literature priority. No specific complete hard coloring is certified here. The simultaneous three-metric, every-origin, mean-distance and center-alignment extensions have not all been independently reproduced in this audit. No exact God's number is claimed. Do not represent the shallow test alone as proof for all depths, or this private commit as a public priority claim.

## SHA-256 of original audit artifacts

The CSV hashes refer to reproducible outputs retained in the original audit archive; those CSV files are not included in this public snapshot. The code and logs are included.
```
4d04539a5acb46be6c0ea36a86e11879c22e244a7762be9b9a6dddb8fdca2221 independent_corner.cpp
48f62f5f8979435bae1c693a58bcc3b52e102398fb66d7d3455647d2c35bdf7c shallow_audit.cpp
514cb8d70cc7cb98a66c58774aa76ec79507097bba1fe1210bea61836a10e2eb corner.log
725d9652637552b283cb14dbe769fe209c95d4bb5544b9879b4515e3fb7c2eac shallow_audit.log
82d272670cd392117c0e9939d9477423ed5a70b422bb618bd14653adeaf60fbd btm_shallow_bins.csv
b340b90225615baaf40ee4170dd8f59a8929a55dc751dce2dc846931576012db sstm_shallow_bins.csv
```
