# CLAUDE_EXP_014 — Exact quotient eccentricities (pattern-database maxima), OBTM and BTM

Round 4, session 4 (2026-12-25), for direction D (explicit unreachable-state
certificates; CLAUDE_FA_007).

## Status

**COMPUTATIONALLY CERTIFIED.** The BFS is exact over the 189 syllables with the true
OBTM/BTM costs, using the move model of EXP_004.

The corner distance distribution reproduces the known 2×2×2 half-turn distribution, as
expected, since each syllable acts on corners as one face turn. This is an independent
check of the model.

## Program

* `quot.cpp`, usage `quot OBTM|BTM CORNER | CENTRE k | WING k`.
* Modes:
  * `CORNER` tracks the full state of the 7 non-anchor corners.
  * `CENTRE k` tracks the coloured centres of the first k colours, with the other colours
    blank, using a combinatorial ranking.
  * `WING k` tracks the positions of the first k labeled wings.
* For wings only positions are recorded. A move maps both stickers of a wing to the two
  facelets of a single new position. The program checks this for all 189 syllables
  before the BFS.
* An earlier draft assumed instead that a wing's reference sticker stays on reference
  facelets. That assumption is false, the program detected it, and it was removed; the
  encoding never needed it.

## Results

Full outputs are in `../../results/CLAUDE_EXP_014_quotients.txt`.

| Quotient | states | OBTM ecc. | BTM ecc. |
|---|---:|---:|---:|
| corners | 3,674,160 | 11 | 11 |
| 1 centre colour | 10,626 | 6 | 5 |
| 2 centre colours | 51,482,970 | 10 | 8 |
| 3 wings | 12,144 | 7 | 7 |
| 4 wings | 255,024 | 8 | 7 |
| 5 wings | 5,100,480 | 9 | 8 |
| 6 wings | 96,909,120 | 10 | 9 |
| corner permutation × 1 colour (EXP_012) | 53,555,040 | 9 | 8 |

Every eccentricity is `log_λ|Q| + 3` to `+6`. Every value is far below 36 (OBTM) or
31 (BTM).
