# Lower bounds from the full corner configuration

## Theorem

For the ordinary six-color 4×4×4, with proper whole-cube rotations
free and a half turn costing one, the following hold.

* Some legal position needs **at least 33 single-slice turns** (SSTM,
  also called single-slice STM or h-s).
* Some legal position needs **at least 30 contiguous block turns**
  (BTM, h-b).

Both are lower bounds on maximum solving distance and hence also on
all-pairs diameter. The two existential statements are separate. The
proof identifies a common corner configuration, without specifying the
rest of a hard position for either metric. It gives neither an exact
diameter nor a result for outer blocks alone beyond what was already
known. See [definitions](DEFINITIONS.md) and [literature](LITERATURE.md).

This is a **computer-assisted proof**. The finite computations, their
independent checks and [reproduction commands](experiments/README.md)
are part of the argument. Only the lemmas described in
[formal/README.md](formal/README.md) have been checked by Lean.

### Strategy

Rokicki's 2011 table counts words after collecting parallel turns. At
32 SSTM and 29 BTM there are already more such words than positions.
But every anchored corner configuration has the same number of possible
completions, whereas the word counts are very uneven. Following Hoey's
1982 suggestion to partition by a quotient, we count separately for
each **permutation and twist assignment** of the corners. One deficit
suffices even if every counted word in that class has a distinct result.

## 1. State space and the only spatial quotient

A single-slice move turns one of the four layers on any axis. A block
move turns any nonempty proper interval of layers, including a single
layer, with all selected layers turning together. Allowed angles are
one, two or three positive quarter turns. These metrics generate the
same configurations since a block is a product of singles.

Use a fixed right-handed coordinate system. Identify positions only by
the colors on the facelets and the action of the 24 proper rotations.
Any corner is uniquely identified by its three colors. The corner
originally at the negative end of all three axes is the **anchor**. Its
eight locations and three twists give 24 poses. The rotation group acts
freely on these poses, since fixing all three colored normals fixes an
orthonormal basis. Thus it acts transitively as well. Exactly one
representative of each position restores the anchor to its original
pose. No reflection, extra color symmetry or division by a stabilizer of
the target will be used.

For each fixed corner configuration with the anchor restored, the number
of visible completions is

$$
F = 24!\,\frac{24!}{(4!)^6}
  = 2014391545704297545527166474649600000000.
$$

Here is the population argument. Temporarily label all centers and wings.
The 4×4×4 legality theorem of Bonzio, Loi and Peruzzi (Theorem 3.1,
[arXiv:1611.07437v1](https://arxiv.org/pdf/1611.07437v1)) allows
arbitrary corner permutations, corner twists summing to zero modulo 3,
arbitrary wing permutations with their forced orientations, and all
center permutations of the corner permutation's sign. This gives
$8!\,3^7(24!)^2/2$ labeled states in a fixed frame. The
[sticker computation](solver/README.md) checks this order separately.
In brief, explicit elements fixing successively longer prefixes of
sticker indices exhibit distinct images at the next index. The nonunit
orbit factors are 24, 21, 18, 15, 12, 9, 6, then 24 down to 2 and 24 down
to 3. Their product attains the upper bound from twist, wing orientation
and parity, so all allowed assignments occur.

No division by two per wing pair is appropriate. Order the two colors
of a wing and take the sign of the determinant of their two outward
normals and the wing's position relative to the cube center. The sign
is nonzero, opposite for the two wings of this pair in the solved cube
and preserved by every turn. Thus colors at a given slot distinguish the
two pieces and there is only one orientation for each piece there.
There are $24!$ wing assignments. For each visible center arrangement
there are $(4!)^6$ ways to label the centers. Exactly half have each
sign, paired by swapping two labels of one color. Thus every visible
center pattern is possible, giving the second factor of F. The anchor
has already fixed the frame, so there is no further factor of 24.

The seven remaining corners have $7!$ permutations and $3^6$ independent
twist choices. Write $C$ for this set of 3,674,160 corner configurations,
$e$ for the solved corners and $N=|C|F$ for the visible population.
A **fiber** is the set of positions with one specified element of C.

## 2. Canonical words cover every path

Any edge of the rotation quotient can be played from its anchored
representative by an allowed turn followed by restoration of the anchor.
Indeed conjugating the turn by the rotation bringing the source to that
representative permutes axes, possibly reverses the order of the layers
and possibly negates the angle. Both generator sets are closed under
these changes. This observation also applies after every intermediate
move, so fixing the anchor never restricts which paths can be taken.

For one axis write the powers of parallel layers in negative-to-positive
order as $(e_0,e_1,e_2,e_3)$ in $\mathbb Z/4$. Parallel turns commute.
The anchor moves by exactly the first power, so restoring it subtracts
$e_0$ everywhere. The normalized action is $(0,c,b,a)$ where
$a=e_3-e_0$, $b=e_2-e_0$, $c=e_1-e_0$. Call this residue a syllable on
that axis and store it as $a+4b+16c$ using digits 0 through 3. The 64
residues add componentwise. On corners the only effect is the power
$a$ of the positive outer face, since the other outer face is fixed.

Let the cost of a residue be the shortest number of allowed moves on
that axis producing it. This is the distance from zero in a 64-vertex
graph. For each interval $[l,h]$ and power $t$ add the vector whose
coordinate at layer $j=1,2,3$ is
$t(\mathbf 1_{l\le j\le h}-\mathbf 1_{l=0})$ modulo 4. Use $l=h$ for
SSTM and all proper intervals for BTM. BFS gives the following numbers
$K_{kr}$ of nonzero residues of cost $k$ and corner power $r$ **per axis**.

| Metric | k | r = 0 | r = 1 | r = 2 | r = 3 | Total |
|---|---:|---:|---:|---:|---:|---:|
| SSTM | 1 | 6 | 2 | 2 | 2 | 12 |
| SSTM | 2 | 9 | 12 | 12 | 12 | 45 |
| SSTM | 3 | 0 | 2 | 2 | 2 | 6 |
| BTM | 1 | 9 | 3 | 3 | 3 | 18 |
| BTM | 2 | 6 | 12 | 13 | 12 | 43 |
| BTM | 3 | 0 | 1 | 0 | 1 | 2 |

The rows exhaust 63 nonzero residues per metric. The two verifiers
compute this table separately, one using residues, one using consecutive
differences. Lean checks the interval sets, costs and entries by finite
reduction. In particular, a nonzero syllable can have power zero. It
still contributes cost and constrains the next axis.

A canonical word here is a list of nonzero syllables with consecutive
axes different. Its weight is the sum of costs. Starting with the empty
word, append the normalized move of each edge. When its axis equals the
last axis, add the residues and delete a zero result. Otherwise append
a new syllable. This preserves the anchored action exactly, maintains
alternation and increases weight by at most one by subadditivity of
the single-axis distance. Induction proves that every vertex within
distance D from solved has such a word of weight at most D. Distinct
canonical words can represent the same vertex. Only coverage is needed.

## 3. Exact count with a prescribed corner endpoint

Let $T_i$ be the positive quarter turn of the positive face on axis $i$
on the anchored corners. For $u\in C$ let $B_d(p,u)$ count canonical
words of weight **at most** $d$ ending at $u$, forbidding last axis $p$.
Use $p=*$ to forbid nothing. The empty word is permitted for every $p$.
For negative budgets set the count to zero. For $d\ge0$,

$$
B_d(p,u) = [u=e] +
\sum_{i\ne p}\sum_{k=1}^3\sum_{r=0}^3
  K_{kr}\, B_{d-k}(i,T_i^{-r}u).
$$

All axes are allowed when $p=*$. Indeed, remove the last syllable of a
nonempty word. Its axis, cost, power and individual residue identify the
removed letter. The remaining word cannot end on that axis and must
reach the indicated predecessor. Conversely each such choice appends
legally. This is a disjoint decomposition of **words**. It uses neither
independence of cubies under a random walk nor any uniformity of word
counts. Each word gives only one visible position. Therefore

$$
\#\{x:\operatorname{corners}(x)=u,\ d(s,x)\le D\}
\ \le\ B_D(*,u).
$$

## 4. A common target and two strict inequalities

Index corners 0 through 7 by xyz bits with x most significant. Corner
0 is fixed. For a corner of odd bit sum, order its outward normals by
xyz. For even bit sum use xzy. These frames all have positive determinant.
Twist at a destination is the zero-based index in the source frame of
the sticker now on the destination's x-normal. The other two follow by
cyclic order. Use this target $u$.

| Destination | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Source corner | 1 | 3 | 5 | 2 | 4 | 6 | 7 |
| Twist | 2 | 2 | 2 | 1 | 1 | 1 | 0 |
| Source axis on destination x | z | y | y | y | y | z | x |

The twists sum to 9, hence this is legal. The census ranks the permutation
lexicographically from zero, multiplies by 729 and adds the first six
source axes as a base-three number with x = 0, y = 1, z = 2, most
significant first. Thus $168\cdot729+(211112)_3=123080$.

The [forward census](experiments/results/census.txt) and
[bidirectional calculation](experiments/results/meet.txt) agree.

| Metric | D | Exact value of B at the target | F minus this count |
|---|---:|---:|---:|
| SSTM | 32 | 1406866057621413458019483009344840466432 | 607525488082884087507683465304759533568 |
| BTM | 29 | 1007574467656414230685562627103782860668 | 1006817078047883314841603847545817139332 |

Both differences are positive. In each case the words through budget D
cannot cover this fiber. At least one position therefore has distance
at least D + 1 from solved. Every move has an inverse of the same cost,
so this also bounds the number needed to solve it. **This proves the
two stated lower bounds**, subject to the reproducible finite calculations.

### Quantitative corollary

Distinct fibers are disjoint. Summing $\max(0,F-B_D(*,u))$ gives a lower
bound on the number of hard visible positions. The forward computation
finds the following. This aggregate was computed by the census alone.
The theorem above needs only the independently checked target.

| Metric | Deficient fibers | At least this many positions beyond D | Fraction of N |
|---|---:|---:|---:|
| SSTM | 511536 | 81135212990407301242939005139694060871155712 | > 1.09% |
| BTM | 1650984 | 580379636453466924632509378608499955654687856 | > 7.84% |

## 5. Verification details and trust boundary

**Forward calculation.** [census.cpp](experiments/census.cpp) constructs
the 24-corner-sticker permutations geometrically. For axis $i$ and the
other two axes $j,k$ in cyclic order, the positive layer sends
$(x_j,x_k)$ to $(1-x_k,x_j)$ in bit coordinates, exchanging the unsigned
normal axes $j,k$. Its inverse pulls each destination sticker back to its
source. Starting from the identity the program checks that all 3,674,160
ranks are reached, that no two visited permutations with the same rank
differ, and that the four-element cycles partition the ranks on each
axis. There is no spatial symmetry reduction in these tables beyond
anchoring.

The three columns at depth d are $B_d(i,u)$, one per forbidden axis.
At zero all three contain the unit mass at solved. At later depths
compute the contribution ending on axis i from column i at the last
three depths. The inner sum uses predecessor index $j-r$ modulo four
in a cycle. A whole cycle is read before overwriting its oldest column.
Sum the contributions and the empty-word indicator for the unrestricted
value, then subtract the individual contributions to recover each
forbidden-axis column. As a check on every depth, if $A_d$ counts all
words of **exact** weight d and $s_k$ is the sum of row k, then
$A_0=1$ and

$$
A_d=\sum_{1\le k\le\min(d,3)}
  (2+[k=d])s_k A_{d-k}\qquad(d>0).
$$

This follows by appending a syllable to a nonempty or empty prefix.
[compare.py](experiments/compare.py) checks cumulative totals against
these values using Python integers. The forward counters have three
base-$2^{56}$ limbs. Before carrying, each limb is a sum of at most 189
normalized input limbs plus an indicator, as the three axes allow 63
nonzero codes each. Even including carry-in this fits in 64 bits.
Subtraction of an axis contribution is componentwise before carrying,
so it cannot borrow. Totals and deficits are normalized after each
addition. Top carries are asserted zero. The separate subtraction for
positive deficits propagates borrows. The results are exact integers.

**Split calculation.** [meet.cpp](experiments/independent/meet.cpp)
uses successive layer differences, separate twist and permutation
actions, a different permutation rank and a full 2×2 depth test.
Set $L=\lfloor(D-1)/2\rfloor$ and $H=D-L-1$. Compute exact-cost counts
from solved to L and cumulative counts from the target to H, in each
case excluding a specified last axis. Inversion preserves axis, cost
and allowed residues, so the latter counts represent forward suffixes
excluding the specified **first** axis. Count words of weight at most L
by the reverse table at solved at budget L, summing over exclusions and
dividing by two. The endpoints are distinct so every such word is
nonempty and counted twice.

Each longer word has one syllable that first carries the cost above L.
For its cost k take every prefix cost $L-k+1\le d\le L$. For every
prefix endpoint, axis i and power r, multiply the exact prefix count
by $K_{kr}$ and the cumulative suffix count from the turned endpoint
with budget $D-d-k$. Both sides exclude i. The suffix budget is at
most H. These disjoint cuts count all remaining words exactly once.
The maximum half budget is 16. Choose a fixed shortest one-axis spelling
of each residue. Concatenation is injective as a spelling of canonical
words since axis boundaries recover the syllables. At most 81 raw moves
and one padding symbol give at most $82^{16}<2^{102}$ partial words.
Thus even weighted sums with 189 terms fit unsigned 128-bit arithmetic.
Each crossing factor is below $2^{108}$, with fewer than $2^{27}$
products. The final sum therefore fits the two 128-bit limbs used in
the program. The two verifiers share the mathematical reduction, with
separate source implementations and no shared transition tables.

**Remaining dependencies.** The proof relies on the legality theorem
or the explicit group-order computation, the physical interpretation
of the moves and the correctness of the reported finite evaluations.
The Lean theorems take the physical action laws, fiber population and
evaluated counts as hypotheses. The two code paths were checked in the
same research session. External replication and an end-to-end formal
proof remain open. No unproved random mixing or search completeness
assumption is used.

