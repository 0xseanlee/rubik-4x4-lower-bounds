# Bidirectional check of individual corner fibers

A second implementation, developed separately from the census, uses no
generated tables, model imports or arbitrary-precision library. Compile with
GCC or Clang supporting unsigned 128-bit integers. From the repository root,

```sh
g++ -std=c++17 -O3 experiments/independent/meet.cpp -o meet
./meet
./meet --extra
```

Each invocation runs the full 2×2×2 FTM depth histogram as a coordinate
check, then counts two fibers. Expect around 1.3 GB of RAM and on the
order of minutes for a whole run. No randomness is used.

## Independent coordinates

The three differences between consecutive layer powers determine the
same-axis block modulo rotations. A contiguous turn adds its power at one
boundary and subtracts it at the other, skipping boundaries on the outside
of the cube. Single layers are intervals of length one. A breadth-first
search produces the cost of every difference triple. The sum of the three
differences gives the power acting on corners. The multiplicities for 1
and 3 agree by inversion.

Index a corner by its three coordinate bits xyz, with x most significant.
Corner 000 stays fixed. The permutation lists the source piece at each
destination in increasing order. Local frames list unsigned normal axes
in the order xyz at corners of odd Hamming weight and xzy at even ones.
The outward normals in these orders have the same handedness everywhere.
A physical transport therefore acts by a cyclic shift of frames. Its twist
is the index in the source frame of the normal pulled back from destination
x. Twists add under composition and sum to zero modulo 3, which is also
checked on all modeled quarter-turn transitions. This lets the verifier
generate the permutation and twist actions separately, with a different
rank from the census.

The default target, rank 123080 in the census, has permutation
`1 3 5 2 4 6 7` and twists `2 2 2 1 1 1 0`. For example its first six
source axes in x/y/z numbering are `2 1 1 1 1 2`. The alternative targets
under `--extra` use census ranks 1019415 for BTM and 3225314 for SSTM.

## Counting a unique cut

For cost limit R, set L = floor((R−1)/2) and H = R−L−1.
Build an exact-cost table to L starting at the identity and a
cost-at-most table to H starting at the target. Each table stores the
counts ending at vertex v **excluding** final axis a. The empty word is
included at its start vertex for every axis exclusion in the cumulative
table and just at depth zero in the exact table. Extend a word by one
block on an allowed axis, distributing multiplicities by cost and corner
power. Because inverses preserve the cost and axis, a backward word
ending away from axis a is exactly an allowed forward suffix starting
away from a after inversion.

Count words of cost at most L directly using the backward table at
the identity. The targets are nonidentity, so each such word appears
under exactly two axis exclusions. Each longer word has exactly one
block that first raises its cost above L. If that block costs c and
its prefix costs d, then L−c+1 ≤ d ≤ L. Sum products of the forward
counts at d, the multiplicity of the crossing block, and the backward
counts at budget R−d−c after applying the block. Both tables exclude
the crossing axis. Since c ≤ 3, only the last three rows of each table
are needed. The code bounds the arithmetic and compares the result
with the fiber size from the group calculation.

## Results

The default invocation gives

```text
BTM 29 1007574467656414230685562627103782860668
SSTM 32 1406866057621413458019483009344840466432
```

The alternative targets give

```text
BTM 29 835556408429374189280933103305520939928
SSTM 32 1204310561442053386623759137062951387136
```

## Checking a common fiber across three metrics

From the repository root, run

```sh
g++ -std=c++17 -O3 experiments/independent/middle.cpp -o middle
./middle
```

Allow about 1.9 GB and several minutes. Compare the output with
[`middle.txt`](../results/middle.txt). The common corner has census rank
310237 with permutation `1 5 4 6 7 3 2` and twists `1 1 0 0 2 2 0`.
This driver includes the coordinate, kernel and arithmetic code of
`meet.cpp`. It uses the same split calculation as above for SSTM through
32 and outer block turns through 33. In the latter metric only one
difference changes per turn, so the cost is the support size of the
difference triple. The cut is 15 for SSTM and 16 for OBTM.

### Accounting for commuting half turns in BTM

Let Mₐ turn both middle layers on axis a by 180°. These three moves are
commuting involutions. Each preserves the other two moves' layer sets,
and the rotations on overlapping layers are diagonal sign changes in
centered coordinates. Remove Mₐ from the cost-one, corner-power-zero
entry on axis a, leaving the ordinary blocks. A run of M moves between
ordinary blocks is called a gap. Cancel pairs, absorb any M whose axis
matches an adjacent block into that block, and order the survivors by
axis. Absorption preserves the ordinary status of a block because adding
Mₐ swaps the two excluded elements 0 and Mₐ of the abelian axis group.
If two adjacent ordinary blocks now share an axis without a gap, combine
them, possibly producing an identity or a new M. Repeat reductions
until none apply. They decrease the number of blocks without increasing
total cost. There must be at least one ordinary block to reach this
nonidentity corner target.

The weight of an endpoint gap is e = (1+z)² since it avoids the adjacent
axis. A gap between distinct axes has weight 1+z. Between identical axes
it must be nonempty and has weight 2z+z². Inversion reverses gaps and
ordinary blocks, with each gap represented by its subset of axes.

For the BTM budget 29 use a cut at 14. At a vertex v, let Xₐ count
words ending with an ordinary block on axis a, and Pₐ count prefixes
ready to precede an ordinary a-block, including the intervening gap.
Use formal series with z marking cost. The forward table starts at the
identity u. The recurrence is

```text
Pₐ(v) = e [u=v] + (1+z) ∑_{b≠a} X_b(v) + (2z+z²) Xₐ(v)
Xₐ    = Pₐ followed by an ordinary a-block
```

The backward table starts at the target and uses cumulative coefficients,
equivalently multiplying both series by 1/(1−z). Both store through cost
14. At the identity v in the backward table, the initial term vanishes.
To count complete words of cost at most 14 we want the degree-14 entry
of e ∑ Xₐ(v). Since ∑ Pₐ(v) = (2+4z+z²) ∑ Xₐ(v), subtract
(1+2z) ∑ Xₐ(v) from ∑ Pₐ(v). Only the last two X rows are needed.

For longer words, distinguish the unique first object raising the
running cost above 14. For crossing cost c and preceding cost d,
15−c ≤ d ≤ 14. Use forward cost d and backward budget 29−d−c.

* An ordinary block on axis a joins Pₐ on the left to Pₐ on the right,
  matching the two vertices by its corner action.
* A nonempty gap joins Xₐ on the left to X_b on the right at the same
  vertex. Use the degree-c coefficient of the corresponding gap weight.
  At the target also allow the empty suffix with multiplicity [zᶜ]e.
  A leading gap alone cannot cross the cut.

A gap expanded in axis order still gives an alternating axis word.
The same 82¹⁶ bound on partial counts therefore applies. The gap split
uses fewer than 2²⁷ products since there are six ordinary crossing choices
of (c,d) and three gap choices per vertex and axis. Each factor is below
2¹⁰⁸. The 256-bit accumulator covers all three counts and their sum.
The final sum is an upper bound on the size of the union of the three
reachable subsets in this fiber.
