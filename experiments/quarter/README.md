# At least 38 single-slice quarter turns

**Theorem.** From any starting vertex of the ordinary visible 4×4×4
cube modulo proper rotations, some position requires **at least 38**
quarter turns of individual layers (q-s). In particular both the
maximum solving distance and the all-pairs diameter are at least 38.
A half turn costs two here. This improves the 37 in [Rokicki's 2011
table](../../LITERATURE.md). This is a computer-assisted proof with
two exact calculations of the critical entry. There is no claim of
priority or of an exact diameter.

## A two-coloring of the graph

Use the [population and anchoring proof](../../PROOFS.md). The sign of
the permutation of the eight corners times the sign of the permutation
of the 24 individual wings is a well-defined sign on visible positions.
In particular the two wings of the same color pair can be distinguished
without any labels. Order their two colors and take the determinant of
the two corresponding outward normals and the vector to the wing from
the cube center. Its sign distinguishes the two solved pieces and is
preserved by every local rotation. Center permutations never enter the
sign.

* An outer quarter turn cycles four corners and has two 4-cycles on
  wings. Its product sign is negative.
* An inner quarter turn fixes all corners and has one 4-cycle on wings.
  Its product sign is also negative.
* A rigid quarter rotation is four such turns and hence positive.
  These rotations generate the 24 proper rotations. Thus the product
  sign descends to the rotation quotient, including after reanchoring.

Every edge therefore reverses this sign. This uses **both** piece
permutations. Corner sign alone is unchanged by an inner turn.
For each fixed reachable corner configuration precisely half its
completions have each sign. Indeed every wing permutation occurs
with every visible center arrangement, and transposing two wings
interchanges the signs. Each half has size

```text
H = (24!)² / (2 (4!)^6) = 1007195772852148772763583237324800000000 .
```

Fix the corner action of rank 123080 relative to the starting corners.
In the frame of [the bidirectional verification](../independent/README.md)
it has source labels (1,3,5,2,4,6,7) and twists (2,2,2,1,1,1,0) after
the fixed corner. Left composition with the starting corner map gives
a reachable corner configuration for any origin. Focus on the H
completions whose product sign agrees with the origin. They are
reachable only in even length. In particular reaching any of them
within 37 would require reaching it within 36.

## Count

Normalize parallel layers to (0,c,b,a) by subtracting the first
exponent. The cost of this residue is

```text
min over t in Z/4 of sum over v in (0,c,b,a) of dist(v+t,0)
```

where dist from zero is 0,1,2,1 for residues 0,1,2,3 respectively.
These are all possible common shifts. For each shift every layer
requires at least its cyclic distance and can attain it independently.
The cost has parity a+b+c since a common shift changes the sum by 4t.
The original number of single-slice quarter turns on the axis has this
same parity. Merge adjacent parallel syllables and delete zero
residues, repeating as needed. The resulting alternating words cover
all paths with no increase in cost, without changing parity or effect.

For each axis, the numbers of nonzero residues by cost and power a on
the corners are

| Cost | 0 | 1 | 2 | 3 |
|---:|---:|---:|---:|---:|
| 1 | 4 | 2 | 0 | 2 |
| 2 | 6 | 6 | 4 | 6 |
| 3 | 4 | 6 | 8 | 6 |
| 4 | 1 | 2 | 4 | 2 |

Let X_i(d,u) count exact-cost words ending on axis i at relative corner
map u. Set P_i(0,u) to the solved indicator and for d positive set
P_i(d,u) to the sum of X_j(d,u) over the other two axes. Negative
degrees give zero. With h the displayed table and T_i a positive turn,

```text
X_i(d,u) = sum over k,r of h[k,r] P_i(d-k,T_i^(-r) u).
```

This follows by deleting the final syllable. Conversely each such
extension has the specified cost and corner map. Add the empty word
at solved corners and sum all X over axes and even d from 2 through
36. At rank 123080 the result is

| Quantity | Integer |
|---|---:|
| H | 1007195772852148772763583237324800000000 |
| Even-cost words through 36 | 516558309204839324658795491559030915072 |
| H minus count | **490637463647309448104787745765769084928** |

Each word has at most one effect from the specified origin. Even
giving each word a different completion leaves the displayed positive
deficit, proving the theorem. No individual hard coloring is identified.
Across all corner maps the forward computation alone gives at least
199276810640315541377345850898411988295745536 destinations at distance
at least 38, more than 2.69% of the visible population from every origin.

## Two exact computations

* [even.py](even.py) calculates the costs by BFS on residues. It uses
  arbitrary-precision integers and the [verified equitable partition
  of all corner-axis pairs](../runs/README.md). The equal weights of
  quarter powers and symmetric sum over the two other axes ensure that
  the partition works in every degree. There is no division by an
  orbit size at the target. For the aggregate, weight by flag-class
  sizes and divide by three because each corner map has three flags.
  A scalar recurrence checks the overall total.
* [split.cpp](split.cpp) uses all 3674160 corner maps in independent
  permutation and twist coordinates, with no symmetry compression.
  It calculates costs by minimizing over the four possible common
  shifts. The left table counts exact costs through 17 from solved.
  The right table from the target counts costs bounded by d and of
  the **same parity** as d through 18, by adding the empty word at
  every even d. Both tables exclude the indicated adjacent axis.
  Reversal and inversion preserve cost. Even words of cost at most
  17 are counted by the right table at 16, summed at solved and
  divided by two since a nonempty word avoids two axes. The target
  differs from solved. For any longer word mark its unique syllable
  of cost k which first takes the cost above 17. Its prefix has
  exact cost d between 18−k and 17, and the suffix has cost at most
  36−d−k with the parity of that budget. The split multiplies the two
  compatible counts over every intermediate corner map, crossing
  axis and crossing power. This counts every admissible word once.

For the split, one shortest raw spelling per residue gives an injection
from alternating words into raw words, by recovering axis boundaries.
Padding to 18 with identities gives at most 25^18 < 2^84 words in a
partial count. Even an intermediate sum of 3 × 64 such terms fits
128 bits. There are 10 × 3 × 3674160 products plus the short term,
below 2^27 terms. The factors are below 2^92 and the total below
2^211. The [existing two-limb accumulator](../independent/meet.cpp)
handles those products with no overflow.

Run from the repository root.

```sh
python3 -B experiments/quarter/check.py
sh experiments/quarter/verify.sh
```

The first checks [saved forward](../results/even.txt) and [split
outputs](../results/split-quarter.txt), the target, inequalities,
and the signs of all 24 rotations, 24 raw moves and their compositions
on the sticker model. The second rebuilds and compares both programs.
Allow 2 GiB RAM. The [Lean implication](../../formal/Sign.lean) uses the externally checked population and numerical count.
