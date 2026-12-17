# Puzzle and distances

A position is a reachable coloring of the 96 facelets of the 4×4×4, starting
with one distinct color on each face. Each sticker is specified by a cubie
in {0,1,2,3}³ and an outward unit normal. Turn both the cubie and its
normals. Four centers of one color are interchangeable. There are no
orientation marks. Identify colorings under the 24 **proper spatial
rotations**, with no other relabeling of colors or reflection.

One move chooses a coordinate axis, a set of layers perpendicular to it
from the list below and an angle of +90°, −90° or 180° about that axis.
Any of these costs one. The inverse of each move is allowed.

| Name here | Layer sets | Distinct anchored moves |
|---|---|---:|
| SSTM (single slice, h-s) | any singleton | 36 |
| OBTM (outer block, h-w) | a nonempty proper prefix or suffix | 27 |
| BTM (block, h-b) | any nonempty proper interval | 54 |

An outer turn uses layer 0 or 3. A two-layer wide turn uses {0,1} or
{2,3}. Three-layer outer blocks are redundant modulo rotations. BTM
also allows {1,2}. All three metrics generate the same positions since
turns on a block factor into single turns and a two-layer wide turn
followed by an inverse outer turn gives an inner single. SSTM and OBTM
have different generators, both contained in BTM.

HTM or FTM on the ordinary 3×3 means only outer turns with half turns
allowed. QTM restricts those to ±90°. We also test the three order-4
quarter-only variants q-s, q-w and q-b. STM can mean different slice
conventions, so use the explicit sets above. An arbitrary simultaneous
choice of exponents for all layers on one axis would define another
metric (ATM).

Graph vertices are rotation classes and edges join classes with
representatives one move apart. Rotation conjugates moves to moves.
For metric M, let d be shortest path length, s the solved vertex,
G(M) = max_x d(s,x), and D(M) = max_{x,y} d(x,y). Solving in reverse
has the same cost. A lower bound on God's Number G in this solving
convention implies the same lower bound on the graph diameter D. We do
not assume vertex transitivity after forgetting center labels. In general
G ≤ D ≤ 2G by the triangle inequality.

Fix the unique corner originally at (0,0,0) in its original position and
orientation. Exactly one representative of each class has this property.
The zero coordinate is the negative end of every axis. Number the other
corners 1 through 7 by their binary xyz coordinates (0 or 3 scaled to 0 or
1). The [model](solver/README.md) specifies the facelet action, order
calculation and validation tests.
