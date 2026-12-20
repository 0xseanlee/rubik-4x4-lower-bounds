# Outer-block quarter turns

**Finite stage theorem.** From any literal target F, at most ten
outer-block quarter turns suffice to reach a signed entrance E.
The specified letters are the two single exterior layers and the
high-side double on each axis, in both directions. This uses only
physical outer blocks. The conclusion holds for each admissible
choice of distinguished pair and every wing pairing.

**Conditional full-cube implication.** Assume the following published
coverage statements in the frames and with the entrance and collapse
conditions of [the signed-cut proof](../bt49/SEVEN.md).

* Every start reaches F in ≤11 OBTM, or reaches E in ≤16 OBTM.
  The fixed-axis radius-12 result and the first-stage distance-12
  case of Mohang Lv's [2026 manuscript, table of earlier certificates](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/paper/en/article.tex)
  suffice. The distance-12 case is reported for 17470 representatives.
* Every E has a legal 3×3 collapse in ≤16 H3 outer blocks, with
  quarter letters restricted to the four nondistinguished outer
  faces, as in the [documented stage assumptions](../quarters/README.md).
* The [3×3 face QTM bound](https://www.cube20.org/qtm/) is 26.

Then **G ≤ 85 OBQTM**. For the first alternative, ≥3 quarter
letters in the word to F give price ≤19. With fewer, the
[two-quarter calculation](README.md) gives price ≤18. The stage
theorem adds ≤10 to E. In the second alternative, ≥3 quarters in the
word to E give price ≤29 directly. With fewer, the original endpoint
also lies in F in its entry frame. Apply the two-quarter lemma to this
F, even if a different distinguished pair is needed. The replacement
costs ≤18 to F and then ≤10 to E. Thus the uniform price to E is at
most 29 in both alternatives. From E, two or more quarters in the
terminal word give price ≤30. Fewer give ≤27 by the earlier
[one-outer-quarter result](../quarters/README.md). The sum is
29 + 30 + 26 = 85. No claim is made here to have recertified
the published coverage computations.

## Independent finite verification

[wide.js](wide.js) constructs center and wing slot permutations from
integer geometry. The coordinate follows [the block proof](../eight/README.md).
The six x masks are computed as a split orbit. LOW is a 12-slot orbit.
From these six seeds with the LOW cut and even wing sign, close under
rigid rotations. The resulting 18 records are also checked to be
closed under all 48 signed spatial symmetries. Wing sign is computed
as inversion parity. Cutting on the other side of every pair does
not change the class.

The center key packs two 24-bit masks and wing sign as in
[literal.js](literal.js). The hash stores the entire nonzero key
and resolves every collision. A second exact integer stores a
21-bit bucket index and a 23-bit canonical cut. Both types of key
are smaller than 2^53. Retain all earlier reverse records and
extend by all 18 letters at each of five iterations. Because the
letters have their inverses in the list, every reverse record admits
a physical continuation of cost at most five. The final iteration
has 845850 center and parity records and 2966514 records with cut.

Enumerate a subset of prefixes of length ≤5 from each starting
center record. A match of the entire center and sign key allows
one to pull a suffix cut back along the prefix by the actual inverse
wing moves. The word is thus legal for any lift having that cut.
When the cut comes from the required class of a physical pairing,
the ordered-pair sign argument ensures admissible entry. Prefix
pruning is useful only for speed. No assumption that pruning
retains shortest paths is needed. A mask enters the hit set only
by a real match or by symmetry of one.

The starting stabilizer preserves the center record. Its elements
permute cuts. Every signed symmetry conjugates any outer-block
quarter turn to another legal outer-block quarter turn of the same
price, possibly on the low side or with reversed sense. This
conjugation is on **positions**, with no reflection played. Since
the goal set is invariant, adding those cut images is sound even
if the conjugated words use letters outside the search subset.
Furthermore split 51 transports to 105, and 60 to 102. The
program checks these equivalences. The other four splits require
direct tests.

As in [the earlier proof](../eight/README.md), if a matching
were missed, its entire class of 1024 canonical cuts would survive.
At a candidate cut build binary compatibility constraints for the
12 choices of distinct partners across the cut. For each two rows
i,j and columns a,b, allow the assignment only when exchanging the
two selected slots with the two partners stays in the residual.
The recursion visits every still feasible assignment by branching
on a minimum-domain row, intersecting remaining domains with its
constraint masks. In particular it cannot reject a genuine missed
matching. If the test rejects a cut, remove its full stabilizer
orbit at once. This is safe since the residual is invariant before
the deletion and a bijection for an image transports back to a
bijection for the tested cut. Invariance is maintained after each
deletion. The test is independent of the C++ search and of the
earlier E014 filter. The stopping threshold applies separately
to every split, irrespective of which parity class is required.

## Observed counts

| Split | Masks hit | Initial residual | After pass one | At termination |
|---:|---:|---:|---:|---:|
| 15 | 828254 | 523824 | 1064 | 0 |
| 51 | 792970 | 559108 | 1542 | 0 |
| 60 | 787765 | 564313 | 1428 | 0 |
| 90 | 909352 | 442726 | 160 | 160 |

All four hit counts agree with the independently generated
[physical path counts](paths10.txt). That agreement checks totals
only. The JavaScript computation establishes its own coverage and
does not rely on equality of the individual sets with that pilot.

## Reproduction

```sh
node solver/transfer/wide.js > wide-result.txt
diff -u solver/transfer/wide.txt wide-result.txt
```

The code ran in a standalone V8 tool session after shell access
failed. The separate [C++ replay](README.md) also passed for all six splits. The input
slot order and double-exchange idea follow Satchit Seth's credited
[BT50 sources](../bt49/README.md), with data under CC BY 4.0 and
code under MIT. This implementation uses no downloaded tables.
