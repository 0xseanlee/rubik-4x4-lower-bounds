# Single-layer and outer-block quarters

**Verified finite statements.** The price of reaching F is at most
16 single-layer quarters or 18 outer-block quarters if an entrance
word in the corresponding family has at most two quarter turns and
arbitrarily many halves. From any F there is a path to E with at most
nine single-layer quarter turns. We use the ordinary visible cube,
proper rotations free, F and E as defined in the [block proof](../eight/README.md).

**Conditional consequence.** Maximum solving distance is at most
82 SSQTM under the three external premises below. There is no new
SSTM or BTM bound here. The [outer-block proof](WIDE.md) separately gives conditional 85 OBQTM.

## Repricing the first stage

[literal.js](literal.js) is a fresh geometric implementation of
[the two-quarter test](../two/README.md). It acts on lexicographically
ordered Cartesian slots. It constructs each physical quarter and
half turn by rotating points. It computes wing parity by counting
inversions. The single-layer alphabet has 36 letters, the outer-block
alphabet has 54 including triples, and the block alphabet has 81.
No supplied distance data are used. For each family search the literal
record with solved center axes, the solved split and even wing sign.
The first half-turn closure gives the four classes of F. Indeed each
family generates the same subgroup of half turns. A wide half turn
and its outer half give the inner half. The full split orbit is
checked in [literal.py](../quarters/literal.py).

The coordinate stores a 24-bit mask for the distinguished pair, a
second 24-bit mask for the union of the two chosen split sides, and
the wing sign. The splits are recovered by restriction to the first
mask and its complement. Packing uses exact integers below 2^49.
For each of the 48 signed coordinate permutations first minimize
the distinguished mask and then the combined mask after independent
complement normalization. All symmetries conjugate the physical
alphabets to themselves and preserve cost. Reflections only transport
words. No reflection is played.

Take the closures after zero, one and two insertions of a quarter
letter, saturating under half turns each time. In the induced graph
propagate prices by increasing distance. The program checks closure
of the two sets under the required transitions, a strictly descending
edge of appropriate price for every positive label, and coverage
of all rows. Induction gives an upper bound for every physical lift.
All three layer histograms matched the earlier C++ generator. The
JavaScript check ran separately after the original runtime failed.

| Family | Classes at ≤1 quarter | Classes at ≤2 quarters | Largest price |
|---|---:|---:|---:|
| Single | 335 | 38796 | 16 |
| Outer block | 450 | 184217 | 18 |
| Contiguous block | 450 | 184217 | 13 |

The first two sizes in each row count starting records up to symmetry
in a restricted search. They do not assert minimum prices in the full
graph. [Exact histograms](literal.txt) start at cost zero.

## Nine single-layer quarters

Apply the [signed-cut proof](../eight/README.md) using the 24 physical
single-layer quarter letters. They turn one of four layers on one
of three axes in either direction. No other letters are needed.
The two search depths are four from a literal record with its cut
unspecified and five back from the 18 rotated entrance records.
A suffix of five digits fits in 30 bits and the full base-64 word
fits in 54 bits. The inverse table pairs consecutive letters. For
each equal center and sign record pull back the suffix cut through
the prefix. Every listed path is replayed using independently generated
sticker source indices, carrying all three masks, the actual cut and
the wing sign to the final target test. The original replay used
a block legality assertion in the sticker generator. Its explicit
list contained only single-layer quarters. The reconstruction tightens
the assertion to the single-layer family.

| x mask | Replayed cuts | Initial residual | After first pass | Final |
|---:|---:|---:|---:|---:|
| 15 | 691822 | 660256 | 2124 | 0 |
| 51 | 676754 | 675324 | 1946 | 0 |
| 60 | 684210 | 667868 | 2196 | 0 |
| 90 | 828998 | 523080 | 106 | 106 |
| 102 | 684210 | 667868 | 2401 | 0 |
| 105 | 676754 | 675324 | 2216 | 0 |

For completeness, fix a pairing whose entire legal class is absent.
Each of its 1024 canonical cuts determines a bijection from its
selected slots to its unselected slots. For every two selected
slots, swapping them with their partners preserves the class.
At each deletion all 1024 masks would therefore have to survive,
since their actual bijections remain feasible. The exhaustive
bijection test in [peel.cpp](../eight/peel.cpp) restricts domains
by pair compatibility and branches on every remaining column in
a selected row. Each final size is below 1024, contradicting the
hypothetical missed class. For split 90 the program stopped below
the threshold after one pass. This establishes coverage without
requiring that the survivor set be empty.

## Whole-cube implication

Assume Byun's [reported tables](http://forum.cubeman.org/?q=node/view/593)
use F with single-layer radius 11 and every E has a legal collapse
of length ≤15 using single-layer halves and the outer quarters of
H3. These are the first two external premises. The third is the
[3×3 QTM bound of 26](https://www.cube20.org/qtm/). The stage
conventions and large external searches remain assumptions.

Take a first-stage word of length at most 11. At least three
quarters give price ≤19. Otherwise the two-quarter lemma gives a
replacement costing ≤16. Every resulting F reaches E in ≤9.
At the terminal stage two or more quarters give price ≤28.
With fewer, the [one-outer-quarter proof](../quarters/README.md)
gives ≤26. Finish on the collapsed cube. The total is at most
**19 + 9 + 28 + 26 = 82**. This uses no joint phase-1/2 certificate.

## Reproduction and status

Run from the root of a clean checkout. The scripts use the unchanged
[block verifier sources](../eight/README.md) and the same
credit and license terms for the slot order and the double-exchange
idea. No upstream code is bundled. Use Node.js, Python 3 and a C++20
compiler with assertions. The expected logs are the observed original
outputs. Both variants now pass from a clean checkout, including the independent
sticker replays and the six residual checks in each family.

```sh
node solver/transfer/literal.js > literal-result.txt
diff -u solver/transfer/literal.txt literal-result.txt
sh solver/transfer/verify.sh 9
sh solver/quarters/verify.sh
```

The 10-quarter outer-block search used five moves on each side.
Per axis the effective letters are each exterior face and the
high-side two-layer turn in both directions. The other end pair
is equivalent by a rigid rotation. [Its counts](paths10.txt)
are preserved as a search result. The independent JavaScript calculation and the C++ replay both verified the stage result.
Run `sh solver/transfer/verify.sh 10` to check the C++ witnesses as well.
The optional second argument to either shell replay is the pinned
absolute BT50 directory for an additional MIT-licensed E014 check.


## Independent replay update

The outer-block C++ replay verified 4,899,076 witnesses. The six
remaining mask counts were 466, 975, 939, 136, 997 and 0. Each is
strictly below 1024. The last split required a second pass.
See [the histogram](replay10.txt) and [the residual log](peel10.txt).
The C++ and JavaScript deletion schedules differ. Each proves its
own sufficient inequality. The independent [source comparison](CONVENTIONS.md)
identifies the external coverage assumptions. Word composition for
both families is checked by [Lean 4](../../formal/TRANSFER.md).
