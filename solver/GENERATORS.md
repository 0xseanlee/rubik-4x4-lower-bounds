# A small constructive certificate for the size of a corner fiber

The following argument gives a second route to the lower bound on
fiber size in [the counting proof](../PROOFS.md). It does not require
an order computation, a sufficiency theorem about legal states or
generators of the full corner group. A single reachable target for
the corners suffices. We work on the six-color 4×4×4.

## Two local operations

Use coordinates 0,1,2,3 and positive right-handed quarter turns.
Let I and J turn layers x = 2 and x = 1, and let A and B turn the
faces x = 3 and y = 3. Write words in playing order, with
[X,Y] denoting X Y X⁻¹ Y⁻¹. Direct action on the slots gives

| Word | Only pieces moved | Support |
|---|---|---|
| [I,B J B⁻¹] | three centers | (1,1,0), (2,1,0), (2,3,1) |
| [I,[A,B]] | three wings | (2,3,0), (2,3,3), (3,3,1) |

Each word cycles the pieces in the order displayed. In the pullback
convention the first slot reads the third. The order-three check,
the supports and all fixed stickers can be verified directly by
applying at most ten quarter turns. [Generators.lean](../formal/Generators.lean)
checks both permutations on all 96 sticker slots and the validity
of the words. Its wing permutation is the product of two cycles on
stickers, one for each sticker of a wing. No auxiliary center labels
are required to play these operations.

## From the two triples to arbitrary even permutations

Rotating a word means conjugating every turn. No regrip is charged
and the resulting word has the same length. In each row the orbit
of the displayed triple under proper rotations is a connected
hypergraph on all 24 slots of that type. Here is a direct proof.

The first and second centers are related by a positive quarter turn
of the whole cube about z, and the second and third by one about x.
For wings the axes are x and y, respectively. Identify each slot
with the rotation sending the second slot to it. This is a bijection
because the rotation action is transitive with trivial stabilizer.
Indeed the position vector has one distinguished absolute coordinate
and two equal absolute coordinates, all nonzero. Among the two signed
permutations matching two such vectors exactly one is proper.
From a vertex g the rotated triple joins g to g times either of two
perpendicular quarter rotations, with an inverse in the first case.
These rotations generate the full rotation group. For instance they
can first move one face to any desired face and then rotate around
its normal to realize any of the four residual orientations.
Hence the hypergraph is connected.

Three-cycles supported on the edges of any connected triple hypergraph
generate the alternating group on its vertices. Start with one triple
and grow the covered set U along intersecting triples. If an edge
adds just one point, conjugate its cycle by the alternating group
on U. This group is transitive on unordered pairs for |U| ≥ 3, and
inversion supplies both directions. We now have every three-cycle
on the larger set. If an edge adds two points v,w at u, conjugation
first gives (a v w) for every a in U. Conjugating one of these by
another, with distinct old points, yields a triple with two old
points and one new point. Apply the one-point case twice. Finally,
every even permutation is a product of three-cycles, by pairing
transpositions and writing each disjoint pair as two three-cycles.

Thus we can permute the wings evenly without disturbing anything
else, and independently permute the centers evenly. One inner
quarter turn has odd wing sign and fixes all corners. Any center
disturbance it causes can be left for the center step.

## Counting completions

From any reachable corner map, choose an arbitrary permutation of the
24 wings. Use the extra inner turn first if odd parity is required,
then correct the remaining even permutation. Their 24! assignments
are visibly distinct by the ordered-normal determinant argument
in [the original proof](../PROOFS.md). For any desired arrangement
of center colors, choose labels within each color so that the change
from the current labeled centers is even. Swapping two assignments
of one color toggles the sign without changing the desired visible
layout. Realize the even permutation with the center operation.
The corner map stays fixed, so the restored anchor excludes any
further rotation equivalence. This realizes at least

```text
24! × 24! / (4!)^6 = 2014391545704297545527166474649600000000
```

distinct visible completions. Every single-slice quarter word is
available in all six metrics, allowing decomposition when necessary.
In the two outer-block metrics an inner slice is a two-layer turn
followed by an inverse outer turn. One can always reanchor each step
as in the counting proof. The [explicit paths](../experiments/results/generators.txt)
hit corner ranks 123080 and 310237 in 13 and 12 outer quarter turns.
Lean verifies the rank-123080 path in its concrete anchored model.
The hypergraph argument and evaluation of the fiber population have
not been formalized.

## Quantitative check

For each piece type the script starts at all rotated seed supports
and enumerates the images of triples under single-layer moves.
All 2024 unordered triples occur. Conjugating by a setup of length
k costs 2k in addition to the seed, and the inverse realizes the
other cycle orientation. Thus an arbitrary pure center three-cycle
costs at most 16 in either single-slice metric. An arbitrary pure
wing three-cycle costs at most 16 SSTM or 18 q-s. These are upper
bounds for these operations, without optimality claims.

Run from the repository root.

```sh
python3 -B solver/generators.py
sh formal/verify_quarters.sh
```

[The script](generators.py) uses the ordinary sticker model. The
Lean equations use the independent lattice action. The two checks
share the two proposed words. The 2024-triple searches are needed
only for the quantitative statement.
