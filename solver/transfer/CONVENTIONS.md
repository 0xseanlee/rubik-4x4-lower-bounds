# External stage conventions for SSQTM 82 and OBQTM 85

Both conclusions are conditional. The checks below compare definitions,
published counts and short layers. They leave two large 4×4 coverage
premises per family and the [3×3 face QTM bound of 26](https://www.cube20.org/qtm/)
as external inputs. Neither reported 52-turn total alone implies the
corresponding quarter bound.

## Interfaces used

Use the [signed-cut definition](../bt49/SEVEN.md). F requires aligned
opposite center pairs, a distinguished pair with one of six unordered
splits, and even wing permutation. E additionally requires LOW to cross
every wing pair with even partner permutation. T requires uniform
centers and paired wings forming a **legal** 3×3 in the actual center
frame. Any proper orientation of the entry frame is allowed. All
lengths in this table count a half turn as one.

| Implication | From every legal start | From **every** E, including changed endpoints |
|---|---|---|
| [82 SSQTM](README.md) | F within 11 single-layer moves | T within 15 single-layer H3 moves |
| [85 OBQTM](WIDE.md) | F within 11 outer blocks or E within 16 outer blocks | T within 16 outer-block H3 moves |

In the R/L distinguished frame H3 has 12 half turns. Six act on
exterior faces. The other six turn inner single layers in SSTM
and two-layer wide blocks in OBTM. Its eight quarters are U, D, F, B in both directions.
The 36-letter first-stage alphabets allow all three powers on their
12 layers or blocks. Triple outer blocks are opposite face turns
up to free rotation. Reflections only conjugate words.

**The terminal alphabet can even be relaxed.** The implication still
holds if the length bound to T uses arbitrary turns of that family.
Every T has even wing sign because permuting entire pairs is even
and the collapsed flip sum is zero. E already has even wing sign.
Outer quarters permute eight wings in two 4-cycles. An inner quarter
permutes four in one 4-cycle. A two-layer wide quarter therefore
also has odd sign. Every half turn and rigid rotation is even on
wings. With at most one quarter in the word, it must be exterior
if present, after replacing any triple blocks by complementary
outer turns and deferring the rotations. The [one-outer-quarter
lemma](../quarters/README.md#second-finite-lemma) applies on any
axis. For two or more quarters direct pricing already gives 28
or 30. This argument removes the need for the precise terminal
alphabet if the universal family length and legal collapse are
known. It does not establish either length.

## Single layers

JiwonByun’s [21 November 2026 report and 25 November tables](http://forum.cubeman.org/?q=node/view/593#comment-3129)
and [v1.0 archive description](https://doi.org/10.5281/zenodo.24416962)
specify six exterior and six interior layers, three powers each,
modulo whole-cube rotations. The enhanced first stage has 18 raw
roots, 331,292,911,950 rows, 6,902,491,710 symmetry classes and
last depth 11. All twelve raw counts agree entrywise with
[Shuang Chen's SSTM table](http://forum.cubeman.org/?q=node/view/541#comment-3009).
His [preceding definition](http://forum.cubeman.org/?q=node/view/541#comment-3006)
requires the three opposite pairs, the R/L six-of-35 split and
wing parity. All sixteen terminal counts agree entrywise with
[Tomas Rokicki's SST stage 3](http://forum.cubeman.org/?q=node/view/541),
total 7,041,323,520,000. Compare also [Chen's description and
correction on axis assignment](http://forum.cubeman.org/?q=node/view/525).

The forum does not give the full SSTM move tables or a complete
description of the terminal parity test. Direct retrieval of the
SSTM source archive returned HTTP 403 in this audit. The forum
also links [v1.1](https://doi.org/10.5281/zenodo.24529895).
Agreement of layer counts does not certify the coordinate maps or
the two coverage assumptions. No 17-turn joint search is needed.

## Outer blocks

[Mohang Lv, 6 December 2026, §§1–3 and Table 1](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/paper/en/article.tex)
uses the 36 exterior and wide turns. The projected target T₁ is F.
Under the change of coordinates `v ↦ (v+3)/2`, both ordered
slot lists in [the geometry](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/research/phase2.py)
agree with [fixed.py](../eight/fixed.py) in all 24 entries each.
The six codes 0,18,28,46,54,56 map to masks 15,51,60,90,102,105
by halving the code and indexing four-subsets of the low seven
bits in increasing numerical order, starting at zero. The first
12 wing slots give LOW. Listing all selected endpoints before
all partners instead of interleaving them costs 66 transpositions,
so the signs agree. At entry the relative partner sign equals wing
sign XOR wrong-side count modulo two. Thus the even conditions
are equivalent to ours.

Only the [all-target distance table](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/data/phase1_distance_check.json)
of Vladislav Kuznetsov and Lv's certificate for **all 17,470**
fixed-axis depth-12 classes are needed on the entrance side.
Fix any distinguished pair. Its label is at most 12. At ≤11
use the path to F. At 12 the [local certificate](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/docs/local-entrance.md)
asserts E within 16 for every compatible matching, both omitted
splits arbitrary. The mixed reductions in the rest of the paper
need not be decomposed. These distance and depth-12 checks remain
external.

For termination, [JiwonByun's OBTM v1.1](https://doi.org/10.5281/zenodo.24245952),
§§1.3–1.4, 5–7, Theorem L2 and the closing correction give the
20 H3 letters above, the entry conditions and the legal target.
The correction matters. Opposite pairs can be assigned to different
axes. The center term in the parity bit need not vanish. The edge
and corner signs must agree **after** changing to the solved center
frame. Compare [Lv's stage indices](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/research/interface.py).
The reported 440,974,716,000-cell search was not repeated.

The OBTM PDF was read from Lv's [release v1.0.0](https://github.com/huskyyy177/obtm52/releases/tag/v1.0.0).
The SHA-256 of `upstream-inputs.zip` matched the [pinned manifest](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/SHA256SUMS).
The PDF and main verification ZIP hashes matched [the provenance
record](https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/data/PROVENANCE.md).
Byun's deposited materials are [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
Lv credits the MIT-licensed Kuznetsov and Chen TPR sources. This
note summarizes the interfaces and supplies its own checks.
No upstream program or archive is reproduced here.

## Small independent layer check

From the repository root run the following in Python 3. This uses
the sticker model for raw F rows and the [projection](../quarters/projection.py)
for terminal keys. Complementing either split of the F row and
swapping the nondistinguished supports are accounted for by first
occurrence naming. The terminal coordinate retains the parity bit.

```sh
PYTHONPATH=solver/quarters python3 -B - <<'PY'
import projection as p
from geometry import C, W, cube, perm, parity, orbit
from cube import apply, inverse

def layers(seeds, moves, edge, depth):
    z, seen, sizes = set(seeds), set(seeds), [len(seeds)]
    for _ in range(depth):
        z = {edge(x,m) for x in z for m in moves} - seen
        seen.update(z)
        sizes.append(len(z))
    return sizes

def letter(g):
    return inverse(bytes(perm(g,C))), parity(perm(g,W))

def row(x,m):
    # Relabel each of the two splits by first occurrence.
    s = apply(x[0],m[0])
    a,b = int(s.index(0)>s.index(1)), int(s.index(2)>s.index(3))
    return s.translate(bytes.maketrans(bytes(range(4)),bytes([a,1-a,2+b,3-b]))), x[1]^m[1]

def terminal(x,m):
    return p.centers(x[0],m), p.pairs(x[1],m)

for metric in ('slice','wide'):
    g = cube.moves(metric)
    h = list(set(g)-set(cube.moves(metric,True))) + p.gen(1) + p.gen(2)
    u = orbit(sum(1<<j for j,v in enumerate(C) if v[0]==3),[perm(m,C) for m in h])
    assert len(u)==12 and orbit(1,[perm(m,W) for m in h])=={1<<k for k in p.L}
    seeds = {row((bytes((s>>j)&1 if p.axis(v)==0 else 1+p.axis(v)
              for j,v in enumerate(C)),0),letter(r)) for r in cube.rotations for s in u}
    print(metric,len(g),layers(seeds,list(map(letter,g)),row,3))
    print(metric,len(h),layers({(p.base,p.origin)},list(map(p.move,h)),terminal,4))
PY
```

The measured raw layer sizes through depths three and four respectively
agree with the reported tables above. The OBTM first-stage comparison
uses the all-target orbit-weighted histogram.

```text
slice 36 [18, 69, 1389, 25518]
slice 20 [1, 3, 40, 419, 4665]
wide 36 [18, 69, 1065, 14568]
wide 20 [1, 3, 34, 356, 3568]
```
