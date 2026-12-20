# Direct audit and repricing of the depth-ten list

**Finite theorem.** Every first-stage class in the pinned list of
2113678 identifiers has a word to the literal target F of length ten
and cost at most **16 BQTM**. The largest price of the chosen words
is 16. This is an upper certificate, with no claim about minimum prices.

**Conditional consequence.** If the list contains every class outside
the radius-nine BTM ball of F, every position reaches F in at most 16
BQTM. In fact a word of block length at most nine with at least two
quarter turns costs at most 16. With fewer, the
[literal shortening lemma](../quarters/README.md) gives cost at most
12. The remaining positions are covered by the finite theorem. With
the [eight-turn entry result](../eight/README.md), its stated terminal
coverage assumption and 3×3×3 QTM 26 we obtain **G ≤ 76 BQTM**
by 16 + 8 + 26 + 26. This implication does not use the declared mask
residuals, the stage-2 coverage computation or the junction argument.
Seth's phase-1 and phase-3 completeness results are still external.

## Sources and reproduction

The [pinned release and commands](../bt49/README.md) specify Satchit
Seth's 2026 BT50 §4, §6 and [Zenodo v1.0](https://doi.org/10.5281/zenodo.25182569)
data (CC BY 4.0). We use the depth-ten list, certificate prefixes,
slot order and move codes, and report new aggregate results.
The external replay uses Vladislav Kuznetsov's MIT-licensed
[phase-1 index](https://github.com/rawcache/gn4x4/tree/ede374f48e0bb4963eb4aec4aebf6c094d097a7d/bt/bt50/third_party/4x4x4-obtm-54-research)
as distributed in the pinned BT50 tree. No upstream code or binary
data are bundled here. From the repository root on Linux x86-64
(little endian, C++20, BMI2 and POPCNT), with the two absolute names
from the audit instructions, run

```sh
sh solver/ten/verify.sh "$bt" "$work/data.tar"
```

Allow 1 GiB RAM and 400 MiB scratch space. The verifier checks the
whole archive digest before extracting just two files. For the
remaining conditional ingredients see [the stage proof](../eight/README.md).

## Independent indexing

Let a select eight distinguished center slots, b one half of its
complement and c one half of a. Use lower numeric masks modulo
complement within each pool for b and c. The fourth field p is wing
permutation parity. Transitions permute the three sets and add the
wing sign modulo two. We use all 48 signed coordinate permutations,
including reflections, on slot sets. These preserve F as a set of
records, conjugate physical blocks to blocks of the same price, and
preserve move sign. They fix the parity coordinate. Reflections are
used to transport paths by conjugation, never played as moves.
Thus a path for a representative works for each class member.
Lifts are unrestricted in the two other center polarities, wing
pairing and corner data.

The external IDs use increasing raw order of the representatives.
Fixed-weight subset rank is increasing mask order. Compressing slots
inside a fixed pool keeps that order. First minimize a. Among its
stabilizer, minimize the unordered b split. Among symmetries fixing
both, minimize the unordered c split. Parity is the low bit. This
nested minimization selects the lexicographic minimum in each orbit:
the transformations attaining any one minimum differ by precisely
its stabilizer. [index.cpp](index.cpp) enumerates these choices.
When the first stabilizer is trivial, every b,c,p is canonical, so
the program can skip 6435 × 35 × 2 consecutive records at once,
directly depositing bits for any requested IDs. For nontrivial
stabilizers it counts final representatives and weights them by
48 divided by stabilizer order. The independently recovered
[totals](index.txt) are 15582 outer blocks, 6902491710 orbits and
331292911950 raw states. The listed rows have weight 101439672.

## Path audit

[geometry10.py](geometry10.py) constructs the 54 physical generators
from the sticker model. Every move row is compared with the pinned
table. The three eight-slot pools, with any one distinguished and each
of its six splits, give 18 literal seeds. [price.cpp](price.cpp)
runs a multi-source reverse search on raw records through distance
four. The 49-bit key stores a, b union c, and p. The two sets b,c
are recovered by intersecting their union with the complement of a
and with a itself. The zero sentinel is impossible and whole keys are
compared on collision. At each breadth-first layer, retain a cheapest
word among shortest paths. Equal-depth improvements finish before
the layer is expanded. Every generator has its inverse in the list.

Raw shell sizes at distances 1 through 4 are 84, 2493, 56643 and
1401492. Every one of the 31483144 six-letter prefixes ends at
distance four. We minimize total quarter cost over the listed
prefixes and retained four-letter tails for each row. The
[price log](price.txt) gives columns cost, prefixes with that
completion cost, and rows with that minimum. Each emitted word has
ten nonzero base-64 digits, least significant first, equal to one
plus the BT50 move index. Byte hashes of representatives and words
are [pinned](hashes.sha256).

[referee.cpp](referee.cpp) obtains every representative again from
the external dense decoder. It compares all four fields, builds the
turns independently as spatial rotations, calculates parity from the
24 wing slots and transports raw four-color strings, with no split
normalization inside a word. Every endpoint has even parity, two
uniform eight-slot pools of nondistinguished color pairs and the
required third split. The [histogram](referee.txt) agrees exactly.
No statement that the initial distances really equal ten follows
from these paths. The reported 1023 residual threshold is checked
as a field value only. Its mask unions are not recomputed here.
