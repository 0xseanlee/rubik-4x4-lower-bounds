# FA_007 — Explicit unreachable-state certificates by quotients and search (direction D)

Status: **FAILED as a route to OBTM 36 / BTM 31 with any heuristic of computable size**.
The pieces have different status:

* the pattern-database maxima are COMPUTATIONALLY CERTIFIED (exact BFS, CLAUDE_EXP_014
  and CLAUDE_EXP_012);
* the search lower bound is a THEOREM from the literature (adversary argument);
* the node counts are exact for the canonical-word tree (IDA* without duplicate
  detection), and are ESTIMATES for ball sizes of distinct positions.

> **Corrections (2026-12-26).**
> 1. The adversary theorem of §3 holds for *one-sided* search from `y` guided by `h`. It does not hold for
>    arbitrary algorithms. The moves are invertible, so two disjoint balls of radii r and s around the two ends
>    certify distance ≥ r+s+1 without visiting every position the theorem lists. Astra found this
>    (ASTRA_VII_002). The bidirectional row of the table covers that case and stays infeasible, so the
>    verdict does not change.
> 2. The sentence in §2 that the costs cannot be split across piece sets is too strong. Costs can be split *per
>    move*: a weighted half-and-half split gives an admissible sum that beats both parts (exact examples by Astra,
>    ASTRA_VII_002, and in CLAUDE_AUDIT_006 §2). The gains found so far are ≤ 1, so `h ≤ 11` is no longer a
>    proven cap for sums. It stays exact for each single database.

Round 4, session 4 (2026-12-25). The owner allotted 25% of effort to direction D. "A
single certified unreachable configuration is sufficient."

## 1. Routes to a single far position

A position `y` with a certificate `d(y) ≥ 36` (OBTM) or `≥ 31` (BTM) would settle a
target. The candidate certificates are:

1. **A quotient bound.** If `π : positions → Q` commutes with the moves, then
   `d(y) ≥ d_Q(π y)`, because any solving word of `y` also solves `π y`. This needs a
   quotient whose eccentricity is at least the target.
2. **Exhaustive search with an admissible heuristic `h`** (A*, IDA*, bidirectional),
   giving a checkable search certificate.
3. **Meet in the middle.** Show that the ball of radius 18 around `y` misses the ball of
   radius 17 around the solved position.

## 2. Exact pattern-database maxima (COMPUTATIONALLY CERTIFIED)

The value `max_z d_Q(z)` is the largest lower bound that the pattern database of `Q`
can ever give. The BFS is exact over the 189 syllables with the true OBTM/BTM costs.

| Quotient Q | states | OBTM max | BTM max | `log_λ\|Q\|` (OBTM) |
|---|---:|---:|---:|---:|
| 7 corners (full state) | 3,674,160 | **11** | **11** | 4.99 |
| centres of 1 colour (coloured) | 10,626 | 6 | 5 | 3.06 |
| centres of 2 colours (coloured) | 51,482,970 | 10 | 8 | 5.86 |
| 3 labeled wings | 12,144 | 7 | 7 | 3.10 |
| 4 labeled wings | 255,024 | 8 | 7 | 4.11 |
| 5 labeled wings | 5,100,480 | 9 | 8 | 5.09 |
| 6 labeled wings | 96,909,120 | 10 | 9 | 6.06 |
| corner permutation × 1 centre colour (EXP_012 toy) | 53,555,040 | 9 | 8 | 5.88 |

*Check.* The corner distance distribution
`1, 9, 54, 321, 1847, 9992, 50136, 227536, 870072, 1887748, 623800, 2644` is the known
2×2×2 half-turn distribution. This is expected, because in both metrics a syllable acts
on corners as one face turn of cost 1. It is an independent check of the move model.

**Combining databases.** A single syllable moves corners, wings and centres at once, so
the costs cannot be split across disjoint piece sets. "Additive" pattern databases are
therefore not admissible in OBTM/BTM. The admissible combination is the maximum. So
every heuristic built from the databases above has `h ≤ 11`.

**Empirical scale (HEURISTIC).** In every computed case the eccentricity is
`log_λ|Q| + (3 to 6)`. A quotient with eccentricity 36 would then need
`|Q| ≳ λ^{30} ≈ 10³⁹` states, within a factor of about `10³`–`10⁶` of `N` itself. Route 1
therefore needs a quotient almost as large as the position space.

## 3. Search: a rigorous lower bound on the work

**Theorem (adversary argument; literature; one-sided search only, see the correction above).** Let `h` be an admissible heuristic,
`h(z) ≤ d(z)`. Consider any algorithm that proves `d(y) ≥ T` while using the graph only
through move generation and evaluations of `h`. On an instance where the bound is true,
it must examine every position `z` with `d(y, z) + h(z) < T`. In particular it must
examine every position within distance `T − 1 − h_max` of `y`.

This is the standard argument behind the optimality of A* (Dechter and Pearl, JACM
1985). If such a `z` were never examined, a graph that agrees with everything examined
but has a short solution through `z` would not be distinguished.

**Node counts.**

| | OBTM, T = 36 | BTM, T = 31 |
|---|---|---|
| radius `T − 1 − h_max` with `h_max = 11` | 24 | 19 |
| IDA* (canonical-word tree, exact count `A(≤ r)`) | 5.5·10³¹ | 1.7·10³⁰ |
| A* (distinct positions, ESTIMATE ≈ ball size, no saturation at this radius) | ≈ 5·10³¹ | ≈ 10³⁰ |
| bidirectional: one frontier of radius ⌊(T−1)/2⌋ (exact canonical count) | 3.3·10²² (r = 17) | 8.0·10²³ (r = 15) |
| hypothetical `h_max = 20`: `A(≤ T−21)` | 7.8·10¹⁹ | 9.8·10¹⁵ |
| hypothetical `h_max = 25`: `A(≤ T−26)` | 2.0·10¹³ | 1.2·10⁸ |

The only rigorous floor on the number of distinct positions is
`|B(y, r)| ≥ |B_G(r)|/|H|`. Elements `w ∈ B_G(r)` give positions `H y w`, and each
position takes at most `|H|` of them. This floor is weak at the available exact radii, so
the A* row is an estimate. The IDA* row is exact.

* **Verdict for `h_max ≤ 11`.** The work is `10³⁰`–`10³²` node examinations. A
  certificate that can be checked independently is at least as large. This is infeasible
  by more than 15 orders of magnitude, against `10¹⁶` operations available here.
* **What would change it.** The table shows a sharp threshold. An admissible heuristic
  worth about 25 (OBTM), or about 20 (BTM), *on the ball around one far position* would
  bring the search within `10¹³`–`10¹⁶` nodes.

  By §2, a pattern database with such values needs about `λ^{21} ≈ 10²⁷` states (OBTM) or
  `38^{15} ≈ 10²³` (BTM). That is not storable.

  No implicit (formula-based) heuristic of that strength is known for any piece set.
* **Symmetry** reduces the work by a factor ≤ 12 (BARRIER_002 §3.3).

## 4. Verdict and scope

* **FAILED** for this round: no feasible explicit certificate exists among quotient bounds,
  PDB-guided search and meet in the middle.
* **Proven:** the database maxima (≤ 11) and the theorem of §3.
* **Not proven:** that no admissible heuristic of value about 20–25 exists on a
  well-chosen far position. Finding one would revive the route.

  A candidate idea, not pursued here, is a heuristic exploiting a large abelian or
  linear invariant with long distances. No such invariant is known for the 4×4×4. Its
  parity invariants give distance 1.

Files:

* `experiments/exp014_quotient_pdb/quot.cpp` (`quot OBTM|BTM CORNER|CENTRE k|WING k`);
* `results/CLAUDE_EXP_014_quotients.txt`;
* the EXP_012 toy outputs.
