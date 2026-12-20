# Eight quarter turns from literal targets to admissible entry

**Finite theorem.** Every position at a literal first-stage target F
admits a path to the signed stage-3 entry E of cost at most **8 BQTM**.
This includes both choices of the cut-parity class. The statement about
both classes means a hit exists for each choice. Use the legal one.
This is an upper bound on a stage. It does not assert optimality.

**Conditional consequence.** Given the three external premises below,
maximum distance to solved on the visible 4×4×4 with proper rotations
free is at most **78 BQTM**. This implication does not require Seth's
depth-ten entrance certificates, his seven-turn stage, or his junction
lemma. It does use first-stage and terminal coverage results.

## Definitions and geometry

Use [literal targets](../quarters/README.md) and
[the signed-cut argument](../bt49/SEVEN.md). We follow the physical
coordinates and parity convention of Satchit Seth, 2026, [BT50
§§4–7](../bt49/README.md), [DOI and data](https://doi.org/10.5281/zenodo.25182569).
The numeric slot order and split codes follow his tables (CC BY 4.0).
We derived the corresponding triples by conjugacy and froze them
for independent replay. The elimination below uses the double-exchange
observation in Seth's §5 and MIT-licensed E014 code. Our two search
programs and the recursive elimination were written for this test.
The optional comparison compiles the original E014 header separately.

Take x as the distinguished color pair. A different proper frame
conjugates quarter turns into quarter turns at the same cost. In F
each center color pair is on the corresponding axis. The x split
ignoring complement is one of the six listed below and the physical
wing permutation sign is even. A cut chooses one wing of each home
edge pair. Complementary cuts represent one mask. Order each pair
with its chosen wing first. Sign relative to the solved LOW-first
list distinguishes the two classes. Under any move the sign of
the ordered list changes by the move's wing sign. Thus if a cut
of the legal class ends at LOW up to complement with even net wing
sign, the partner permutation is even. Even physical wing sign
then implies the even side-interchange condition at E. See the
[full argument](../bt49/SEVEN.md). The center, wing and sign
conditions are simultaneous, and no corner data is constrained.

Number slots as in [fixed.py](fixed.py). The y,z,x center pools are
successive bytes. The first 12 wing slots give LOW. For every path
track the distinguished pool, its split modulo complement, the
unordered split of the other 16 centers, the cut modulo complement
and the wing sign. Every move permutes slots and transports each
complement, hence these are exact updates. Targets are the six
standard records with solved pool positions, the six splits, LOW
and even sign, closed under proper rotations. There are 18 records.
In the aligned frame, exchanging the two nondistinguished axes can
be realized by a quarter rotation around x with sign changes. This
preserves the allowed split family and LOW up to complement.
The two other center polarities are unrestricted.

## Exhaustive certificate

[paths.cpp](paths.cpp) uses physical ±90° turns on the four singles,
the high-side two-layer block and the middle block of each axis.
All 36 letters are legal in BQTM. Every omitted physical quarter
turn is equivalent to one of these up to rotation by complementing
an end interval and reversing the angle. Coverage needs only the
legality of the letters retained. Start at the rotated targets,
extend backwards through four moves, store a suffix for each key.
From each literal split enumerate forward words through four moves
with the cut left symbolic. Match all other fields and pull each
suffix cut back through the prefix. Keep one word per cut. Integers
use base 64, least significant digit first, nonzero move digits,
and at most eight digits. The generator's order is axis x,y,z,
then layers 0,1,2,3,23,12, then angles +90°,−90°. Digits start at 1.

[replay.cpp](replay.cpp) checks **5,019,430** explicit cut and word
records without the join algorithm. It consumes independently
generated [sticker source lists](sticker.py), recomputes the wing
sign by inversions and applies each physical step to the unnormalized
masks. It checks length, alphabet, balance, no duplicate masks, and
membership in the rotated target set at the end. Each table has
2²³ bytes, indexed by the canonical mask with highest bit clear.
Byte 255 means absent. The proof only requires the recorded paths.
All six arrays also matched byte for byte a separate pilot using
the distance-only ordered-map join of [join.cpp](../bt49/join.cpp)
adapted to 36 quarters and depth 4+4 with the original sticker tables.

| x mask | Seth code | Certified masks | Residual | Survivors after one pass |
|---:|---:|---:|---:|---:|
| 15 | 0 | 850783 | 501295 | 172 |
| 51 | 18 | 804889 | 547189 | 500 |
| 60 | 28 | 819865 | 532213 | 244 |
| 90 | 46 | 919139 | 432939 | 12 |
| 102 | 54 | 819865 | 532213 | 336 |
| 105 | 56 | 804889 | 547189 | 503 |

## Why every pairing is hit

There are C(23,12) = 1352078 canonical balanced masks. Each matching
has 2¹² cuts before complementation. Flipping one pair toggles class,
and flipping all twelve preserves it. Each class thus has exactly
1024 distinct canonical cuts. Assume an entire class misses the table.
For any one of its masks S the pairing induces a bijection from S to
its complement. Exchanging two members of S with their two partners
produces another mask of the same class, necessarily in the residual.

[peel.cpp](peel.cpp) visits residual masks in ascending order. For
each S and pair of rows i,j it builds the matrix of distinct column
pairs a,b for which the exchange is still in the current residual.
Restrict each row to columns supported for every other row. Try every
remaining column of a row with least choices, intersecting all other
rows with the corresponding compatible columns. Recursion is exhaustive
since any valid bijection survives those intersections. A zero row
rejects that branch. Distinctness is imposed pairwise. If no bijection
survives, delete S immediately. Induction shows that no cut of the
hypothetical missed class could be deleted, since its actual bijection
would always work. Fewer than 1024 masks survive for each split, a
contradiction. Using neither class bit in this test proves the claim
for both. The independent E014 support and matching filter finishes
with zero masks for each split in two rounds. Its synchronous order
differs from ours, so survivor counts need not agree.

## Conditional calculation

1. Assume the phase-1 diameter bound 10 BTM to F of Seth §4. If a
   word of length at most 10 contains ≥2 quarter turns it costs at
   most 18 BQTM. Otherwise the [literal lemma](../quarters/README.md)
   replaces it with a path to F costing at most 12 BQTM. Its new
   endpoint is allowed by the uniform eight-turn theorem.
2. Assume the terminal coverage of Seth §7. Every E state except
   the 56 specified keys has a word of length ≤14 using only half
   turns and outer quarter turns of H3 to a legal collapse. With ≥2
   quarters this costs ≤26 BQTM. Otherwise the
   [one-outer-quarter lemma](../quarters/README.md) gives ≤23.
   For the [56 exceptions](../bt49/tail/README.md), the physical
   words cost 18 for eight, 20 for sixteen and 23 for thirty-two.
   Thus every E admits cost ≤26 to a legal 3×3×3.
3. Assume the [3×3×3 QTM theorem](https://www.cube20.org/qtm/) of
   26. Every face quarter turn is one physical outer quarter turn.

Concatenating gives 18 + 8 + 26 + 26 = 78. The large external
phase-1 and phase-3 searches have only a partial local audit.
This result concerns maximum solving distance, with no all-pairs
or priority claim. It gives no BTM improvement by itself.

## Replay

From the repository root on Linux with Python 3 and C++20, assertions
enabled, run the following. The first two steps replay earlier lemmas.
The main command regenerates transient witnesses, checks all of them,
compares [hashes](tables.sha256) and [counts](replay.txt), and
recomputes the [residual proof](peel.txt). Allow 1 GiB RAM and
200 MiB temporary disk. For the optional cross-check use the absolute
path to the BT50 directory from the [pinned checkout](../bt49/README.md).

```sh
sh solver/quarters/literal.sh
sh solver/quarters/verify.sh
sh solver/eight/verify.sh
# Or include the independent upstream residual filter
sh solver/eight/verify.sh "$bt"
```

An early seven-block pricing pilot left some cuts at price twelve.
An extra search limited to quarter turns preserving the x pool also
left exceptions at price nine. Neither pilot excludes other paths.
The theorem above uses a new 36-letter search and direct pairing
coverage. During development one replay started before later witness
files were written and stopped on the missing file. The complete run
read all six in order.
