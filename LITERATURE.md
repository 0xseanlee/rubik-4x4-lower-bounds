# Literature and conventions

Checked 2026-12-17 UTC. The comparisons below concern the maximum distance
**from solved** for an ordinary six-colour 4×4×4, with same-colour centres
indistinguishable and proper whole-cube rotations free. In this convention
the solved eccentricity is a lower bound on the all-pairs diameter.
The upper bounds below are for solving. They require a separate argument
to apply to arbitrary pairs of visible positions.

## Reference values before the calculations in this repository

| One turn of 90°, 180° or 270° | Choices after fixing one corner | Published counting lower bound | Smallest solving upper bound located, as reported |
|---|---:|---:|---:|
| SSTM, one layer anywhere | 36 | 32 | 52, Byun |
| OBTM, a block touching a face | 27 | 35 | 52, Lv |
| BTM, any nonempty proper contiguous block | 54 | 29 | 50, Seth |

Counts include both directions of a quarter turn. E.g. the two opposite
two-layer wide turns through opposite angles are equivalent modulo
rotation. The two inner layers together give a BTM turn outside both
other sets. For quarter-turn-only versions in the same row order, the
corresponding lower bounds reported by Rokicki are 37, 41, 33.

### Primary sources for counting and the corner projection

* Dan Hoey, [*Lower bounds for the 4x4x4 (Long)*](https://www.math.rwth-aachen.de/~Martin.Schoenert/Cube-Lovers/Dan_Hoey__Lower_bounds_for_the_4x4x4_%28Long%29.html),
  Cube Lovers, 1982-06-01. Fixes the DLB corner, counts canonical
  same-axis runs and uses corner permutation parity to prove 41 in
  quarter-turn OBTM. His final section, “Directions for future hacks”,
  explicitly proposes counting words separately by quotient, giving the
  729 corner orientation patterns as an example. This is a direct
  precedent for the method. He does not report SSTM or BTM bounds there
  using the full anchored corner state. In the sentence giving 40 and
  47 before the parity refinement the two labels appear transposed.
  The concluding parity calculation and [short announcement](https://www.math.rwth-aachen.de/~Martin.Schoenert/Cube-Lovers/Dan_Hoey__Lower_bounds_for_the_4x4x4.html)
  distinguish coloured 41 from marked 48.
* Bruce Norskog, [*Number of 4x4x4 positions for up to 5 moves*](http://forum.cubeman.org/?q=node/view/235),
  2011-07-10 and subsequent comments. Defines all six metrics and the
  corner anchor. Exact small-depth shells give useful checks, e.g.
  through depth four SSTM has 1, 36, 999, 27,186, 738,096, OBTM has
  1, 27, 567, 11,742, 243,152 and BTM has 1, 54, 2,070, 78,649, 2,973,289.
  Use the positions column, before the additional symmetry quotient.
  In the [August 7 comment](http://forum.cubeman.org/?q=node/view/235#comment-2519)
  Norskog also partitions his shallow BTM enumeration by corner and
  partial edge information.
* Tomas Rokicki, [*Lower Bounds for n x n x n Rubik's Cubes (through n=20) in Six Metrics*](http://forum.cubeman.org/?q=node/view/236),
  2011-07-18, unnumbered table, row 4. Gives 32, 35, 29, 37, 41, 33
  in columns h-s, h-w, h-b, q-s, q-w, q-b respectively. His July 20
  comment explains the parity refinement for q-w. See also Herbert
  Kociemba's [2011-08-03 approximation](http://forum.cubeman.org/?q=node/view/239),
  explicitly qualified by its author as lacking a strict error estimate.
* So Hirata, [*Probabilistic estimates of the diameters of the Rubik's Cube groups*](https://arxiv.org/pdf/2404.07337v7),
  v7, 2024-10-01, §VI. Equation (74) factors the count using a corner
  anchor. Tables VIII and IX predict 41 and 48 for the 27- and 18-turn
  choices. These are probabilistic estimates. In particular, equation
  (79)'s 11,721 for the seed count at depth three differs from Norskog's
  11,742 OBTM positions.

### State space

* S. Bonzio, A. Loi and L. Peruzzi, [*The first law of cubology for the Rubik's Revenge*](https://arxiv.org/pdf/1611.07437v1),
  v1, 2016-11-22, §3, Theorem 3.1 and Corollary 3.1. In the labelled
  12-slice action the sign of the centre permutation equals that of the
  corner permutation, the total corner twist vanishes modulo 3 and the wing
  permutation determines wing orientations. Their group order is
  `8! · 3^7 · (24!)² / 2`. Each visible centre pattern admits
  `(4!)^6 / 2` label assignments of either prescribed sign. Divide the
  resulting visible count by 24 for the rotation quotient. D. Salkinder,
  [*n × n × n Rubik's Cubes and God's Number*](https://arxiv.org/pdf/2112.08602v1),
  v1, 2021-12-16, Theorem 19 and Corollary 6 at n = 4 also give the
  stabilizer and visible count before this last division.
* Bruce Norskog, [*Why the positions do not form a group*](http://forum.cubeman.org/?q=node/view/231#comment-2456),
  2011-04-02. Identifying centre labels gives cosets. One cannot infer
  that the resulting position graph is a Cayley graph by treating those
  cosets as group elements.

### Computer-assisted upper bounds

These are cited as reports. Their large exhaustive searches have **not**
been independently reproduced here. All numbers below allow half turns.

* [Chen, 2013-09-30](http://forum.cubeman.org/?q=node/view/525) reports
  OBTM 57. [Rokicki, 2015-03-03](http://forum.cubeman.org/?q=node/view/541)
  reports replication and SSTM 56, BTM 53. Chen's comments report
  [OBTM 55 on March 7](http://forum.cubeman.org/?q=node/view/541#comment-3006)
  and [SSTM 53 on March 9](http://forum.cubeman.org/?q=node/view/541#comment-3009).
* JiwonByun, [2026-11-15](http://forum.cubeman.org/?q=node/view/592)
  reports [OBTM 53](https://doi.org/10.5281/zenodo.24190725) and
  [BTM 51](https://doi.org/10.5281/zenodo.24190741).
  [November 21 post and November 25 stage tables](http://forum.cubeman.org/?q=node/view/593)
  report [SSTM 52](https://doi.org/10.5281/zenodo.24416962) via a
  joint first two stages in 17 turns, a third in 15, then 20 outer
  turns. The generator definition in the text resolves the ambiguous
  “slice-squared” title. The forum posts and the three DataCite abstracts
  were checked. Direct Zenodo archive retrieval returned HTTP 403.
* Mohang Lv, [*A 52-turn upper bound for the 4×4×4 cube in the outer block turn metric*](https://doi.org/10.5281/zenodo.24890453),
  2026-12-06, [manuscript §1, Theorem 1](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/paper/en/article.tex).
  Visible positions modulo proper rotation, OBTM. Uses 32 turns for
  reduction and 20 for the collapsed cube. Relies in part on Byun's
  stage-3 calculation and external finite searches.
* Satchit Seth, [*The 4x4x4 Cube Can Be Solved in 50 Block Turns*](https://doi.org/10.5281/zenodo.25182569),
  2026-12-14, [revised manuscript §1, Theorem 1](https://github.com/rawcache/gn4x4/blob/ede374f48e0bb4963eb4aec4aebf6c094d097a7d/bt/bt50/paper/bt50_paper.tex).
  BTM, 16 + 14 + 20 using a saving at a stage boundary. The introduction
  quotes 29 as the counting lower bound. The [author's description](https://github.com/rawcache/gn4x4/tree/ede374f48e0bb4963eb4aec4aebf6c094d097a7d)
  describes solving every legal scramble. We use this interpretation
  despite the manuscript's “Cayley graph” terminology.

### Smaller cubes

* Dik T. Winter, [*More on the Cube (2x2x2 in this case)*](https://www.math.rwth-aachen.de/~Martin.Schoenert/Cube-Lovers/Dik_T._Winter__More_on_the_Cube_%282x2x2_in_this_case%29..html),
  1992-05-10. Full depth distributions on 3,674,160 positions with
  one corner fixed, including 2,644 at HTM distance 11 and 276 at
  QTM distance 14.
* T. Rokicki, H. Kociemba, M. Davidson and J. Dethridge,
  [2010-07 announcement and counts](https://www.cube20.org/),
  3×3×3 face HTM 20. [2013 journal record](https://doi.org/10.1137/120867366)
  checked via Crossref. [Rokicki and Davidson, 2014-08](https://www.cube20.org/qtm/)
  give face QTM 26. The sites describe the computations and exact
  diameters. No inner or wide turns in either comparison.

## Search scope

The search included Cube Lovers [indexed messages](https://www.math.rwth-aachen.de/~Martin.Schoenert/Cube-Lovers/)
and [archived mail](http://cubeman.org/cube-archives/cube-lovers/),
Domain of the Cube forum posts and comments, the
[Speedsolving table](https://www.speedsolving.com/wiki/index.php/God%27s_Number)
as a secondary pointer, arXiv metadata for “Rubik” and “God's number”,
DataCite metadata including “4x4x4 cube”, “OBTM”, “SSTM” and “turn metric”,
and targeted public GitHub repository searches. The wiki's 55, 53, 53
for OBTM, SSTM, BTM predate the recent reports above. No higher rigorous
SSTM or BTM lower bounds than the 2011 table were found in this search.
It cannot exclude unpublished calculations, unindexed sources or
different terminology. No claim of priority is made.

