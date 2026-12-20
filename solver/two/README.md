# A two-quarter shortening lemma and adaptive entrance

**Finite theorem.** If some word of half turns and at most two
quarter turns reaches a literal first-stage target F, there is a
path to F with price at most **13 BQTM**. This holds for any choice
of distinguished opposite colors. The second word is free to use
more quarter turns and to reach a different target.

**Consequence for the whole cube, conditional on external coverage.**
The [depth-ten verification](../ten/README.md) leaves only one row
with chosen price above 15. Changing the distinguished pair avoids
that row. In combination with the finite theorem, this gives
**G ≤ 75 BQTM** under the three assumptions below. There is no new
bound here on maximum solving distance in BTM.

## Verification of the lemma

Use the records (a,b,c,p) of the [first-stage audit](../ten/README.md).
The eight slots a contain the distinguished pair. The two other
color pairs occupy the split b of the complement. The split c of a
records the distinguished colors. Each split is unordered. The wing
sign p must be zero on F. The 18 roots are the three axes times the
six possible unordered splits, with each opposite pair on one axis.

Let H denote all physical half turns and Q all physical quarter turns,
including inverses. Generate the roots, close under H, expand by
one Q, retain previous records and close under H, then repeat the
expansion and closure once. This produces nested sets A and B after
one and two expansions. Every reversed word of the required form
ends in B. On B seek paths back to F using any number of quarter
turns, staying inside B and charging halves two. This restriction
can only increase the price of a successful path.

[close.cpp](close.cpp) works up to the 48 signed coordinate
permutations with the 54-letter alphabet including rotations by
equivalence. It uses the [sticker generator](../ten/geometry10.py)
and propagates integer costs. Its transient table has a row for each
representative, giving a,b,c,p, membership of A and the cost label.
[check.cpp](check.cpp) is a separate integer-geometric verifier.
It expands each representative under the 48 transformations,
inserting normalized four-color strings with one bit for wing sign.
Each hash collision is resolved by comparing the entire encoded key.
All images of a row have the same labels. Different rows may not
share an image. Every symmetry, including reflections, permutes
the 81 physical generators by conjugation and preserves their costs
and wing signs. Thus tests on each representative imply the same
tests on its entire orbit. Reflections are transformations of the
problem used to transport words, never moves.

The verifier requires the following sufficient conditions on the
actual rows. It does not assume correctness of the generator.

* The zero labels are exactly F, contained in A. Every one-step
  neighbor of F lies in A. The literal family is H-invariant, since
  H preserves axis pools, the allowed split orbit and wing parity.
* A and B are H-closed and all Q-neighbors of A belong to B.
  Together these conditions prove inclusion of every required
  record, even if a search were to generate extra rows.
* From each positive label d there is a physical move of price k
  to a row labeled at most d−k. The checker uses all 81 letters.
  Induction on d therefore gives a path of cost ≤d, for every lift.
  Each split and parity update is independent of the discarded
  color choices and wing identities.

There are 450 inner classes and 184217 classes in the larger set,
covering 8262510 raw records. All labels are ≤13. There are 472
at 13. See [the histogram](labels.txt). This is an upper certificate
and need not give unrestricted distances.

## Avoiding the last expensive class

For any opposite color pair count its eight centers on the three
geometric axes, then sort the counts. This profile is invariant under
the entire spatial symmetry group. For the sole price-16 record in
the [list witness](../ten/README.md), the distinguished profile is
(2,3,3), and the other profiles are (2,2,4) and (2,3,3). The
zero-based row is 429733, with fields (198413,7084050,67076,1).
[exception.py](exception.py) checks the uniqueness and the three
profiles on the pinned witness hashes.

For any of the three choices of distinguished colors assume every
position either reaches the corresponding F in ≤9 BTM or is in the
published list. This is implied by Seth §4 and the claimed completeness
of the depth-ten list. The original fixed choice suffices as a premise
for all three: proper relabeling of home colors sends any chosen pair
to the standard pair and preserves wing sign. Equivalently, the raw
coverage quantifies over all (a,b,c,p) irrespective of the color names.
The subsequent stages work in the corresponding frame.

Start with one choice. If the record is the exception, distinguish
the pair of profile (2,2,4). That choice cannot be exceptional. In the
list case the witness costs at most 15. In the ≤9 BTM case, three or
more quarter turns give price ≤2·9−3 = 15. With at most two, the
finite theorem gives ≤13. The uniform continuation applies to either
endpoint. Add [eight quarter turns to E](../eight/README.md), ≤26
for legal collapse assuming Seth §7 terminal coverage and ≤26 for
the external 3×3 QTM result. Thus the total is **15+8+26+26=75**.
The two large 4×4 coverage computations have not been fully reproduced.
The calculation avoids reliance on stage-2 mask residuals.

## Replay

```sh
sh solver/two/verify.sh
sh solver/ten/verify.sh "$bt" "$work/data.tar"
sh solver/eight/verify.sh
sh solver/quarters/verify.sh
```

The first command is self-contained and uses C++20 and Python 3.
Allow 1 GiB RAM. The second also verifies the exception against the
[credited external inputs](../bt49/README.md), including Satchit
Seth's tables and prefixes (CC BY 4.0) and the MIT-licensed index
by Vladislav Kuznetsov. The [Lean declarations](../../formal/Literal.lean)
prove label descent and the adaptive conditional composition. They
take finite certificates and coverage as hypotheses.
