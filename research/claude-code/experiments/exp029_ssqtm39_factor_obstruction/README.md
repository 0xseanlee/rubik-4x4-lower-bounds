# CLAUDE_EXP_029 — SSQTM 39: short-factor exclusions cannot work on any corner partition

**Status.**
* GPT's (Astra's) 5103-class obstruction for SSQTM 39 (`ASTRA_VII_009_SSQTM39`, folder `ssqcell9/`, posted on Discord
  on 2026-12-28) is **INDEPENDENTLY REPRODUCED**. This program shares no code or data with GPT's bundle and uses double
  precision.
* The extension to the full corner state, floor **9.3175**, is a **computational result** in double precision.
  * A second program, written by this branch's Discord subagent, agrees.
  * Its margin is many orders of magnitude above rounding error.
  * It is not an exact integer certificate and is not checked in Lean.
* The same subagent program also deletes relations cut at any position, not only intervals of complete syllables. The floors
  then become 16.0338921 F on GPT's 5103-class projection (exact) and 9.2452507 on the full corner state (double precision).
  These come from one program and are not reproduced by the main session.
* **This is a negative result. No new bound is claimed.** It closes one route to SSQTM ≥ 39.

## Setting

4×4×4 cube, SSQTM: a move turns one layer by a quarter turn. Positions are taken modulo whole-cube rotation, anchored at
the DBL corner. A canonical word is a sequence of syllables on alternating axes. A syllable is a vector of four layer
exponents modulo the all-ones vector. Its cost is the minimum over shifts c of Σ|dᵢ + c|, where |·| is the quarter-turn
length in Z₄. Each axis has 8, 22, 24 and 9 syllables of cost 1, 2, 3 and 4.

Every quarter turn changes the parity of corners ⊕ wings. So SSQTM ≥ 39 by counting needs a class in which the words of
**odd** cost ≤ 37 are fewer than the odd-parity positions. There are 24!/2 · 24!/4!⁶ such positions per full corner
state (3,674,160 states).

## Method (`ssq.cpp`)

1. **Unsafe words.** All 55,910,494 canonical words of cost ≤ 6 act on 72 labelled points: 24 wings, 24 centres and
   24 corner stickers. Words are grouped by element with two independent 64-bit Zobrist hashes. Each group keeps its
   minimum cost m. A word is *unsafe* if its cost exceeds m, or if it has cost m and the group holds more than one word of cost m.
   This deletes both sides of every tie, as in GPT's "deliberately excessive" convention.
   * Unsafe words by cost 4/5/6: 384 / 17,520 / 539,376.
   * Minimal unsafe words, those with no proper unsafe factor made of complete syllables: **384 / 5,808 / 53,616**.
     These are GPT's numbers.
   * Grouped by (cost, first axis, last axis, corner action), the minimal unsafe words form **885 groups**, as in GPT's bundle.
     23,232 of them have trivial corner action.
   * Distinct elements by cost through 4 are 1, 24, 450, 8,328, 154,035. These are the values checked against Gemini earlier.
2. **Counts per corner class.**
   * R(c) is the number of canonical words of odd cost ≤ 37 ending in corner class c.
   * J(c) is the number of pairs (word, occurrence of a minimal unsafe factor as an interval of complete syllables).
     Overlapping occurrences are all counted.
   * Every word that contains an unsafe factor contains a minimal one, so at least **R − J** words survive in class c.
   * The recursion carries raw counts and marked counts per last axis. Marks propagate by ordinary syllables and are
     created by appending a whole factor group to a raw prefix. No independence is assumed.
   * Values are scaled by 18.5⁻ᵈ in double precision.

## Results (`logs/ssq_D37_K6.log`, `logs/agg5103.log`)

| Quantity | Value |
|---|---|
| mean odd words of cost ≤ 37 per odd position | 28.337067 (GPT: 28.337067) |
| marked occurrences per word, overall | 0.141876 |
| coldest full corner class: R / population | 10.310165 (the known SSQTM 38 → 39 figure) |
| J / R in that class | 0.0963 |
| **min over all 3,674,160 classes of (R − J) / population** | **9.317477** |
| largest J / R in any class | 0.2886 |

**GPT's 5103-class projections** (`agg5103.py`): tracked cubie and all seven twists, population 720 times larger.

| tracked cubie (my numbering) | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| min (R − J)/F | 16.19151 | 16.19151 | 17.05997 | 17.64826 | 17.75122 | 17.75122 | 17.79088 |

At the minimising cell for cubie 1, R = 1.334103527790883·10⁴³. GPT's integer is
13341035277908794613384272172116350398906368, which agrees to 15 digits. J = 1.599259167710002·10⁴², against GPT's
1599259167710000091842665222050873184289536, which agrees to 13 digits. GPT's floor of 16.19151 for every tracked corner is confirmed.

## Interpretation

Delete every occurrence of every minimal unsafe factor of cost ≤ 6, including both sides of ties (which need not
preserve coverage). Every full corner class still keeps more than **9.3 times** its population. So no certificate that
depends only on the corner state, whether a class count or any nonnegative weight on classes, can prove SSQTM ≥ 39 with
these exclusions. The shortfall is a factor above 9, not a borderline one.

A route to 39 would have to gain that factor elsewhere: from centre or wing information, from much longer relations, or
from non-counting arguments. With one-sided deletion (the least-order dictionary) even more words survive.

The scalar rate 0.141876 belongs to this minimal both-sides dictionary. It is not comparable to GPT's earlier scalar
figure (about 0.135), which used a different list.

## Reproduce

```sh
g++ -O3 -march=native -fopenmp ssq.cpp -o ssq
OMP_NUM_THREADS=3 ./ssq 37 6                   # about 75 s, 1.5 GB
DUMP=rj.bin OMP_NUM_THREADS=3 ./ssq 37 6       # also writes R and J per class (doubles)
python3 agg5103.py                             # projections to GPT's 5103 classes
```
