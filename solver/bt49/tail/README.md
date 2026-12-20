# BTM reductions for all 56 listed last-layer keys

**Finite theorem.** Every legal entry state having any one of the
56 specified keys has a legal 3×3 collapse within **14 block turns**.
The certificate gives eight paths of length 13 and 48 of length 14.
It uses no preceding move. These are upper bounds only.

The unchanged [key list](junction_keys56.json) is Satchit Seth's
`stage3/junction_keys56.json`, © 2026 Satchit Seth, from
[Zenodo v1.0](https://doi.org/10.5281/zenodo.25182569), reproduced
under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
The full digest and manifest checks are [here](../README.md).
Our [words](words.txt) are new search output. Each line starts
with a zero-based key index, then gives physical BTM turns in
playing order. A token alht rotates layers l through h inclusive
on axis a (0=x,1=y,2=z) by t positive right-handed quarter turns.
All positions use coordinates 0 through 3. No intermediate frame
change is needed when playing these words.

## How to check a universal claim on a finite key

Use the definitions of E, LOW, HIGH and admissibility in
[the stage-2 proof](../SEVEN.md). Read all wing positions in
lexicographic order. LOW is the orbit of the first one under
half turns and outer quarters on y,z. The 12 edges are in
lexicographic order after setting the inner coordinate to the
midpoint. The key lists a permutation ψ of these edges, the
three center masks for y,z,x and the parity difference bit b.
On each axis a mask selects the four positive colors in the
lexicographically ordered eight slots. Masks are taken up to
complementing any two axes. The HIGH wing in edge i has its
partner in the LOW slot of edge ψ(i). Slot names here refer
to positions, independent of the identities of their occupants.

For a replay put name i at LOW slot i and name ψ(i) at HIGH
slot i. This fixes no physical wing identities. Any other naming
is a common permutation D of the names, so the initial corner
sign bit must be b XOR sign(D). Track the moves' corner sign
toggle t and final edge names e relative to our chosen names.
The parity difference after pairing is b XOR t XOR sign(e),
because sign(D) cancels. Require every final pair to match,
every center face to be uniform in a proper frame and this
difference to equal the frame's axis permutation parity. Indeed
a whole quarter rotation is even on corners and odd on the edges
and on the three unoriented axes. The identity follows for any
rotation by composition. Complementing two initial center masks
changes the frame by a proper diagonal rotation and leaves the
test unchanged.

Corner twist sum is always zero. Each word is checked to act
evenly on the 24 wing slots, preserving the even sign at entry.
When edges are paired, permuting whole pairs acts evenly, so this
sign counts interchanges within pairs modulo two. It is the
collapsed edge flip sum: order the two normals on each edge
and distinguish the wings by the sign of the determinant of
these normals with the position vector. Exchanging the two
normals exchanges the two sides, and proper rotations preserve
that determinant. Changing home and destination conventions
affects an even number of terms. This proves all three legality
conditions for **every** lift.

## Search and independent verification

In the restricted stage alphabet add four actions on opposite
outer faces: U/D', U'/D, F/B', F'/B. Each turns both exterior
layers through the same spatial quarter angle. Up to a rigid
rotation this costs one inverse middle-block turn. Rigid rotations
can be deferred by conjugating the following physical moves.
This allows a search that leaves the original 29-generator metric
while retaining its compact coordinate. We built a backward ball
through seven, then searched from the five representative classes
after a middle-block turn and a frame change. Symmetries supplied
candidate words for the remaining keys. Correctness is independent
of search pruning, symmetry assumptions and the depth labels.
Both checkers read ordinary fixed-frame moves directly.

```sh
python3 -B solver/bt49/tail/check.py
python3 -B solver/bt49/tail/stickers.py
```

[The first](check.py) uses forward integer cubie coordinates and
checks the preceding universal argument for every record, including
the pinned list hash, legal intervals and exact index coverage.
A first draft incorrectly grouped the sorted y,z slots in consecutive
fours. It failed the uniform-face check. The corrected version groups
by the actual face coordinate. [The second](stickers.py) uses the
96-sticker pullback model to build actual representative colorings,
testing all four diagonal center polarities per key. It aligns
the centers by finding a proper rotation and checks the paired
colors, flip sum and permutation parities on all 224 replays.

## Scope

If Seth's external stage-3 coverage result holds, every other
entry key has restricted distance at most 14. The finite theorem
then gives **uniform BTM reduction from entry in 14**. With the
external 16-turn entry and 3×3 HTM 20, this gives 50 independently
of the junction argument. It does not prove the large coverage
premises. Likewise any start admitting a 15-turn entry has a
conditional solution within 49. A universal bound of 49 would
require more, in particular handling the 16-turn entrance case.
