# Finite model and order certificate

From the repository root, run

```sh
python3 -B solver/check.py --orders-only
python3 -B solver/check.py
python3 -B solver/check.py --sympy
```

The first two commands require only Python 3. The third also cross-checks
group orders using SymPy (tested with 1.14.0). The full BFS keeps millions
of positions in memory. Allow about 1 GiB and tens of seconds. No step
enumerates the full order-3 or order-4 state space. Keep assertions enabled.

## Conventions

`Cube(n)` indexes stickers by the coordinates of their cubie in
`{0,...,n-1}³` and an outward normal. The axes x, y, z have indices
0, 1, 2. `turn(axis, layers, amount)` rotates the indicated layers
by a signed number of right-handed quarter turns, including both positions
and normals. A move is a byte permutation with `p[destination] = source`.
Thus `apply(state,p)[i] = state[p[i]]`. To do p then q use `apply(p,q)`.
Starting from `identity` distinguishes every sticker. Starting from
`solved` retains only colors. `canonical(state)` minimizes over the
24 proper spatial rotations without relabeling colors.

For order 4, `moves('slice')` offers individual layers and `moves('wide')`
offers outer layers and adjacent pairs starting at a face. The third
option `moves('block')` offers every nonempty proper contiguous block. Each power
1, 2, 3 costs one. These generate the same group since a pair is two
commuting singles and an inner turn equals a pair followed by the inverse
outer turn. The block option contains the singles and only adds
products of singles. For orders 2 and 3 the reference tests use `moves('outer')`
with all powers (FTM) or with `quarter_only=True` (QTM).

For a fixed axis, four layer exponents e₀, e₁, e₂, e₃ have the same
action modulo a whole-cube rotation as 0, e₁−e₀, e₂−e₀, e₃−e₀ (mod 4).
The latter fixes the negative corner. On corners alone this is the
positive-end face turn of the order-2 cube by e₃−e₀. If instead exponents
are relative to layer 3, the first digit e₀−e₃ is the negative of that
turn. Inverting all four exponents preserves cost for every metric here.
`check_residues` checks all 256 tuples for each axis, verifies that
the anchored permutations distinguish all 64 residues, and compares
the induced permutations on 24 corner stickers with the order-2 model.

## Computer-assisted population proof for order 4

Let G act on **labeled** stickers with the cube in a fixed frame. A lower
bound on its order suffices for counting arguments. The self-contained
`orbit_witnesses` calculation also lets us identify the exact order.

1. Pick a total order on sticker indices, corners first, then wings, then
   centers. Start with all positive single-layer quarter turns. Each witness
   is a generator, a product of previous witnesses or the result of sifting
   such a permutation. The code sifts g by scanning indices i. At each step
   g fixes all earlier indices. Skip fixed points. If a stored witness t
   sends i to g(i), replace g by t⁻¹ ∘ g, still in G and now fixing i too.
   Otherwise store this witness and stop. Each row therefore exhibits
   distinct nonidentity images of i under the subgroup fixing earlier
   indices. The identity supplies one additional image. By orbit-stabilizer,
   the product of these row sizes including identities is a lower bound.
   No assumption of saturation or random sampling is involved. The cap of
   100 on the search loop only limits which products are tried.
2. The script checks the nonunit factors, in order, against
   `24,21,18,15,12,9,6`, then every integer from 24 down to 2,
   then every integer from 24 down to 3. The product is
   `8! · 3^7 · 24! · 24! / 2`.
3. The matching upper bound follows from three restrictions. Corner
   orientations are cyclic shifts of the three normals ordered with
   positive determinant. The total shift is zero modulo 3, verified on
   the generators in `check_order` and additive on composition since the
   permutation of the corners merely reorders the sum. On each wing, fix
   an ordering of its two sticker colors. The sign of the determinant of
   their two normals and the cubie's position vector relative to the cube
   center is nonzero and preserved by proper rotations. Thus at a given
   destination exactly one of the two sticker assignments has the required
   sign. Finally corner and center permutation signs agree. An outer quarter
   turn cycles four corners and four centers. An inner quarter turn fixes
   corners and cycles two disjoint sets of four centers. Therefore at most
   half of the center permutations can accompany given corner and wing data.
   This proves equality, so every assignment allowed by these restrictions
   occurs.
4. A color-preserving permutation must fix each corner individually. The
   two wings of any color pair have opposite determinant signs in the solved
   state for the same ordering of colors, so each wing must also be fixed.
   Thus precisely the even permutations among the `(4!)^6` within-color
   center permutations preserve the solved colors. The orbit of solved
   colors has size `|G| / ((4!)^6 / 2)`.
5. All proper spatial rotations belong to G by turning all layers. Their
   action on the colorings is free, since a rotation preserving the coloring
   would have to fix the position and the three distinct normals of a
   uniquely identifiable corner. Divide by 24 to get
   **7401196841564901869874093974498574336000000000** states.

This proof trusts the Python computation of witness rows and of the
generator checks. The separate Schreier–Sims computation uses the same
sticker geometry. Neither relies on a precomputed order table.

## Distance tests from solved

The BFS chooses the unique representative fixing the pose of the corner
initially at (0,0,0). After each generator, one proper spatial rotation
restores that pose. This correction is independent of the other pieces.
The set of generators is closed under conjugation by proper rotations
(checked in the script), so BFS on the resulting moves counts shortest
distances modulo rotations. On order 3 with outer turns, each orbit so
obtained has exactly one representative with the original centers, giving
the ordinary fixed-center distances.

| Order | Metric | Comparison | Last depth | Positions there |
| --- | --- | --- | ---: | ---: |
| 2 | FTM | [Jaap Scherphuis, column totals](https://www.jaapsch.net/puzzles/cube2.htm) | 11 (exhausted) | 2644 |
| 2 | QTM | [same, row totals](https://www.jaapsch.net/puzzles/cube2.htm) | 14 (exhausted) | 276 |
| 3 | FTM | [Cube20 distance table](https://cube20.org/) | 5 | 574908 |
| 3 | QTM | [Cube20 QTM distance table](https://cube20.org/qtm/) | 5 | 93840 |
| 4 | single slice | [Norskog][n] | 4 | 738096 |
| 4 | single slice, quarter only | [Norskog][n] | 4 | 154035 |
| 4 | wide | [Norskog][n] | 4 | 243152 |
| 4 | wide, quarter only | [Norskog][n] | 4 | 53379 |
| 4 | block | [Norskog][n] | 4 | 2973289 |
| 4 | block, quarter only | [Norskog][n] | 4 | 693356 |

[n]: http://forum.cubeman.org/?q=node/view/235

The script checks every intervening shell. The order-2 reference
distributions also appear in [Dik T. Winter, 1992-05-10](https://www.math.rwth-aachen.de/~Martin.Schoenert/Cube-Lovers/Dik_T._Winter__More_on_the_Cube_%282x2x2_in_this_case%29..html).
For order 4 use the original 2011-07-10 post by Bruce Norskog, column
“positions” for each metric. His “twists” coincide with wide turns here
modulo rotations. No order-3 or order-4 diameter computation is claimed.
