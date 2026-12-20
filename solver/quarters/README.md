# Repricing the two parts of reduction separately

These are two finite shortening results and **conditional** numerical
implications. They concern maximum solving distance on the visible
cube up to proper rotations. The external 4×4 reduction searches
are not certified here. See [the audit](../bt49/README.md).

| Family | One-quarter entrance h bound J | One-outer-quarter reduction q bound L | Conditional G in q |
|---|---:|---:|---:|
| Contiguous blocks (b) | 12 | 23 | **82 BQTM** |
| Single layers (s) | 9 | 26 | **86 SSQTM** |
| Outer blocks (w) | 15 | 27 | **86 OBQTM** |

Here h charges one per move, q charges two for half turns and one
otherwise. Counts below of quarter turns in an h word exclude half
turns. The proof can replace the entire word.

## Precise premises for the numerical implications

Use entry E from [the signed-cut proof](../bt49/SEVEN.md) and target
T of solved centers and paired wings with legal 3×3 collapse. Let
H3 allow all half turns of the chosen family and the quarter turns
of the four outer faces perpendicular to the two nondistinguished
axes. Fix frames within a stage, with free rotations between stages.
Assume every start has an entrance word to E of h length at most A
and a subsequent H3 word to T of h length at most B, using a choice
of budgets from the second column. Assume also that **every** E
position has an H3 word to T of length at most D.

| Family | Allowed (A,B) | D | Provenance for the assumptions |
|---|---|---:|---|
| b | (15,15) or (16,14) | 15 | Seth §§7–8 and preceding stage calculations |
| s | (17,15) | 15 | Byun, single-slice stage tables |
| w | (16,16) or (17,15) | 16 | Lv, earlier, mixed and final entrance certificates, using Byun's stage 3 |

These are assumptions about the **stage structure** as well as the
numbers. A black-box h upper bound does not suffice. For w, the mixed
route in the fixed-axis distance-four case uses 6+11 entrance turns
and 15 stage turns. A distance-three mixed seed with 9+15 and up to
eight preceding turns fits the same budgets. We explicitly require
this split or the shorter entrance across all propagated cases.
For s and w the H3 and entry conventions of the reported searches
are additional premises wherever the accessible summaries omit
them. The final premise in each row is the 3×3 QTM upper bound 26.
See [sources and dates](../../LITERATURE.md).

**Proof of the implications.** If the chosen entrance contains at
least two quarter turns, its q price is at most 2A−2. A stage word
with at least two quarter turns costs at most 2B−2. Otherwise the
second finite lemma below gives price at most L ≤ 2B−2, in every
row. This gives 2(A+B)−4 for reduction.

If the entrance contains zero or one quarter turn, the first lemma
gives a replacement of q price at most 2J−1. The endpoint may have
changed. Apply the uniform D premise there and use the same stage
argument, costing at most max(L,2D−2). This gives totals at most
51, 45, 59 respectively for b,s,w. Either way the reduction costs
at most 56, 60, 60. Adding the outer finish proves the table.

## First finite lemma

If E is reachable by an h word with at most one quarter turn, E
is reachable in q price at most 2J−1. In particular no geodesic
to E of h length greater than J can have fewer than two quarter turns.

Work in an entrance frame. Each half turn preserves E. It preserves
the color axes, the allowed split family, the LOW set, wing sign and
cut legality. Thus a word of only half turns means we already have
entry. For a word h₁ Q h₂, with h₁,h₂ half-only, omit h₂. Reverse from
E by one quarter turn and then half turns. The entrance cut, pulled
back to the initial position, is a cut of the actual pairing. In
the reverse search keep the following data.

* The distinguished eight center slots, their four-four split, and
  the unordered eight-eight split of the remaining sixteen slots.
* The wing cut modulo complement and the wing permutation parity.

These quantities update deterministically on every move. Forgetting
which side of either center split came first causes no error.
Interchanging the other two axes is a proper quarter rotation about
the distinguished one up to sign choices, preserving LOW up to
complement and preserving the allowed family of distinguished splits.
Either polarity of the distinguished split is permitted. The 12
allowable four-subsets and all other center masks and bits give
12·70²·2/4 = 29400 keys in the four-frame quotient. The full center
orbit is checked in [projection.py](projection.py). The wing parity
tracks the change of cut legality, by the ordered-block argument.
Thus another reverse path to the same data, inverted on the actual
initial position with its pulled-back cut, reaches E. No pairing
choices are substituted along that path.

The six initial records each have the standard color axes, an allowed
distinguished split, the LOW cut and parity zero. The search applies
all quarter moves, then closes under all half moves by BFS. It
includes all physical blocks, even rotationally redundant ones.
The last nonempty layers b,s,w are 12,9,15 including the initial
quarter. This proves the lemma. [Shell counts](entry.txt) are in
order b,w,s (indices 0,1,2). [entry.cpp](entry.cpp) uses permuted
bitsets on [sticker-derived moves](entry.py).
[alternate.cpp](alternate.cpp) independently builds the geometry,
uses a packed four-color string, and normalizes by first occurrences.
Both compare keys in full on hash collisions and agree at every depth.

## Second finite lemma

If a legal reduction is possible with half turns and at most one
**outer** quarter turn, its q cost is at most L. The output word
may have more than one outer quarter turn.

Conjugate the move sequence by a proper rotation so the possible
quarter turn is about y. Align the target's centers by a choice of
home color frame. Equivalently follow the inverse sequence from a
legal collapsed position in this frame. The reversal uses arbitrary
half turns and possibly one U or D quarter turn. The following
coordinate is sufficient.

* The 24 center signs in their three proper axis blocks modulo
  complementing any even number of blocks, and a bit equal to
  corner permutation parity XOR the permutation parity of the
  edge names read from LOW slots.
* The partner involution on the 24 wing slots. Each pair spans LOW
  and HIGH. The baseline pairs are the two slots of each edge.

At T the bit is zero and the partner involution and center colors
are the solved ones. On every permitted move the LOW set is
preserved. The bit therefore changes by the move's corner sign XOR
its LOW permutation sign, independently of names. The involution is
conjugated by the wing move. The number of opposite-side home wings
on LOW is even at T by legal collapse and remains even. Returning
to the initial key makes the centers uniform up to a proper diagonal
rotation, pairs all edges and enforces matching corner and edge signs.
The diagonal rotation is even on edges and corners. Aligned edge
flip sum is even: changing the LOW side convention independently at
edges changes the home and destination counts by equal parity.
Corner twist sum is conserved. Thus return to this key suffices
for T, including legality. This is also Seth's Bridge 2 restricted
to the diagonal frames.

Let H mean all half moves and Q the four U,D quarter moves. Compute
the following **separate** finite sets from the solved key.

1. Close the center and bit projection under H and Q. There are
   5040 values.
2. Close the partner projection under H (64 values), take the union
   with its Q images and again close under H. There are 5632 values.

Every possible inverse sequence with at most one quarter turn ends
in their product. Now allow **any number** of Q steps inside that
product. Search the induced graph with H cost two and Q cost one.
All 28385280 pairs are reached. Since every internal edge is
reversible, each has a path back to the solved key. This proves
the second lemma without any assumption that abstract key counts
are physical state counts. The largest labels are upper bounds in
the full metric. The induced graph may exclude shorter paths.

[scan.cpp](scan.cpp) sweeps by distance over transitions generated
from the sticker model. The independent [reference.cpp](reference.cpp)
uses Seth's regenerated H3 tables with a 12-edge permutation and
a priority queue by integer cost. All [layers](induced.txt) agree.
The pilot calculation mistakenly used center row 0 of the sorted
reference table as solved, giving a spurious nonempty cost-one
layer. The independent model caught this. The corrected code reads
the explicit CENTER3 record (solved index 6238). Only the corrected
comparison is used.

## Reproduction

Run from the repository root. The first command has no external
data dependency. The second includes the reference comparison and
expects the pinned [quick audit](../bt49/README.md) output at the
absolute path shown. Use g++ with C++20 on little-endian Linux.

```sh
sh solver/quarters/verify.sh
sh solver/quarters/verify.sh "$bt/out/s3coord"
```

The published table definitions and comparison data are credited to
Satchit Seth (2026, CC BY 4.0), see [source and license](../bt49/README.md).

## First-stage targets without the wing cut

Let F be the literal first-stage targets of [Seth §4](../bt49/README.md),
using one distinguished color pair. The three pairs of center colors
are on three respective geometric axes, the distinguished split is
in the allowed family of six unordered splits and the wing permutation
is even. F does **not** constrain the pairing. The following lemma
also applies with the same F and different generating sets.

**Lemma.** If F can be reached with at most one quarter turn and
arbitrarily many half turns, it can be reached in at most six block
turns, eight outer-block turns or six single-layer turns, respectively,
using the same family as the hypothesis. In particular, every shortest
first-stage word longer than the corresponding threshold contains at
least two quarter turns.

Choose the frame of the endpoint so that the distinguished axis is x.
Up to rigid rotation there are six terminal data records. Rotations
preserve wing parity and conjugate the chosen physical generators into
the same family. Each half turn preserves F in both directions. In
particular half turns alone generate the entire twelve-subset orbit
on x for each family. Thus after reversing a path from F we may ignore
any leading half turns by choosing the resulting seed instead. Take one
quarter turn, then close under half turns by breadth-first search. Keep
the two unordered center splits and wing sign as in the entrance
lemma, dropping the cut. Equal records update identically because
permutations transport complements. Every realization of a reached
record therefore has the recorded path back to F. Pre-marking the
seeds at depth zero is valid because they are closed under half turns.

[The sticker calculation](literal.py) pushes subsets of the 24 slots.
[The second implementation](alternate.cpp) uses a four-symbol color
string, canonicalizes by first appearances and derives wing signs
from integer geometry. Both recover [all layers](literal.txt), in
order b,w,s, including totals 4279,4267,3331. These are sizes of
restricted searches in a chosen frame. No full first-stage diameter
or lower bound on distance in an unrestricted metric is implied.

```sh
sh solver/quarters/literal.sh
```
