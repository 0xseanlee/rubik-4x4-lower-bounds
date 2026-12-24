# OPEN_PROBLEMS — BTM and OBTM lower bounds (priority override 2026-12-24)

## OP-1  OBTM G ≥ 36  (immediate target; relevance confirmed by audit)

Current best: 35 (Rokicki 2011). Gap at budget 35: global words/population =
2.2571; best corner fiber 2.2482 (CLAUDE_EXP_001). Corner conditioning alone is
useless for OBTM (fibers nearly uniform). Needed: a ≥ 2.26× reduction of a
*rigorous covering* word count at weight ≤ 35, i.e. the growth rate 20.7305 must
fall on average by 2.30% per unit weight (to ≤ 20.254; corrected in rev. 2).

Candidate techniques, in order:
1. **Relation pruning in the labeled group** (CLAUDE_PROOF_001). Enumerate the
   ball of the anchored *labeled* group `G` under OBTM syllables up to weight 5
   (cumulative 5.30·10⁶ words) and then 6 (cumulative 1.10·10⁸ words; ~3–4 GB with exact 3×64-bit
   keys), record the `≺`-least word of every element, extract the minimal
   reducible words, and count the factor-avoiding language by a transfer matrix.
   First measure the *group* shell ratios (not visible ones): the visible
   redundancy at d = 4 is only 0.137%, so success needs longer relations to add
   up. Calibration (3×3 HTM shell counts recalled from the cube20.org distance
   table, **not re-verified in this session**): the shell ratio falls from
   ≈13.345 (d=4) to ≈13.20 (d≈10) against the canonical ≈13.348 — local relations of length up to
   ~20 matter there. Assess whether weight ≤ 6 relations suffice before
   building exact big-integer machinery.
2. **Prefix pruning with visible equality** (CLAUDE_PROOF_001, `P`): constant-factor
   gain only, but free once the ball is enumerated.
3. **Wing-sign refinement** (CLAUDE_PROOF_002; OP-3): needs a fiber with minority
   sign share < 22.24% at budget 35 — unlikely, cheap to test.
4. Combine 1–3 multiplicatively only if the combined language is still counted
   exactly (product automaton × corners × sign).

## OP-2  BTM G ≥ 31

Current best: 30 (project candidate). Gap at budget 30: best fiber 17.844×
(average 59.255×). The growth rate 38.2510 must fall on average by 9.16% per
unit weight (to ≤ 34.748; corrected in rev. 2). BTM has far more short relations than OBTM (visible redundancy
1.95% at d = 4; shell ratio already −1.17% below canonical at d = 4), so relation
pruning is more effective here, but the gap is ≈3.5× larger in log terms (≈4.0× per unit weight). Honest
assessment: not reachable by corner conditioning + weight ≤ 5 relations unless
the group shell ratios keep falling fast; measure first (same pipeline as OP-1,
BTM ball to weight 4 = 3.11·10⁶ words, weight 5 = 1.19·10⁸ (cumulative)).
Other ideas to evaluate: finer quotients on which BTM mixes slowly (BTM has 9
corner-fixing cost-1 residues per axis, which is why corner fibers are
non-uniform: min/avg 0.30 at 30); a quotient with a larger stabilizer structure
might add another factor.

## OP-3  Wing-sign split statistics (cheap experiment, not yet run; both metrics)

Success criterion (CLAUDE_PROOF_002 §4; FA_002 erratum): some fiber `u` with
minority sign share `σ(u) < F/(2·B_d(u))`, i.e. below 22.24% for OBTM at 35 and
below 2.80% for BTM at 30. The gain has no a-priori cap; rev. 1 of FA_002 wrongly
said “at most 2×”.

Extend `margins.cpp` to state `(u, s)` with `s = Σ (b+c) mod 2`; report, per
budget, `min_{u,s} B_d(u,s)/(F/2)` for OBTM at 35 and BTM at 30.

## OP-4  Verify the commuting middle-block relation (CLAUDE_CONJ_001)

Hand derivation: x-middle-block half acts on pieces with x ∈ {1,2} as the 180°
rotation about x; y-middle-block half likewise for y ∈ {1,2}. A wing has two
coordinates in {0,3}, so no wing lies in both blocks; the shared pieces are the
8 centers of the ±z faces, which both blocks map within themselves by commuting
180° rotations; pieces in exactly one block are never moved into the other.
Hence the two commute on labeled states. In BTM each costs 1, giving one
weight-2 coincidence per axis pair (3 total) — exactly the observed
2073 − 2070 = 3. In OBTM `(0,2,2,0)` costs 2 (`L2 R2` up to rotation), giving
weight-4 relations. To do: check on the 96-sticker model with labeled centers.

## OP-5  Exact OBTM integer table

No exact OBTM fiber/global table exists in the repository. Needed for any
rigorous OBTM claim; reuse `experiments/census.cpp` limb arithmetic with the
OBTM kernel (interval filter `l==0 || h==3`).

## Out of current scope (suspended by owner)

SSTM, SSQTM, OBQTM, BQTM, ATM lower bounds; all upper bounds, including
CLAUDE_CONJ_002 (SSQTM ≤ 79 / OBQTM ≤ 82, an **unverified conjecture** recorded
in `proofs/CLAUDE_CONJ_002_quarter_upper_composition.md`); Lean formalization
(Lean not installed). Drive: creates confirmed, delete deliberately untested
(CLAUDE_AUDIT_002).
