# Research update — 20 December 2026

AI-assisted research coordinated by 0xseanlee. Not peer reviewed; no historical priority claim. Proper cube rotations are free. G denotes maximum solving distance, not all-pairs diameter.

| Metric | Candidate lower bound | Upper bound |
|---|---:|---:|
| SSTM | 33 | 52 (external report) |
| BTM | 30 | 50 (external report) |
| OBTM | 35 (Rokicki 2011) | 52 (external report) |
| SSQTM | 38 | 82 (conditional) |
| OBQTM | 41 (Rokicki 2011) | 85 (conditional) |
| BQTM | 33 (Rokicki 2011) | 75 (conditional) |

## Single-slice quarter-turn lower bound

The product of corner and wing permutation signs flips under every single-layer quarter turn and is invariant under rigid rotations. At anchored corner rank 123080, the same-sign half-fiber has 1007195772852148772763583237324800000000 completions. Two reported exact calculations count 516558309204839324658795491559030915072 even-cost canonical words through cost 36. The positive deficit implies a candidate lower bound of 38, since same-sign endpoints cannot be reached in odd length. The population and canonical coverage arguments remain subject to review.

## Conditional upper bounds

BQTM 75 = 15+8+26+26: adaptive distinguished color pair, eight-quarter signed entrance, legal collapse, and 3x3 finish. Depends on completeness of Seth's first-stage depth-ten list and earlier coverage, terminal coverage, and the 3x3 QTM bound.

SSQTM 82 = 19+9+28+26: assumes Byun's first-stage radius 11 and terminal radius 15 with the required entrance and move alphabet, plus the 3x3 QTM bound.

OBQTM 85 = 29+30+26: assumes Lv's first-stage/entrance coverage (F within 11 or E within 16 OBTM), legal terminal collapse within 16 H3 outer blocks with the specified quarter alphabet, and the 3x3 QTM bound.

These are conditional research announcements, not standalone proofs or independently reproduced global upper bounds. The [supporting proof packages](QUARTER-TURNS.md) now include runnable checks, expected results and the external assumptions. BTM 49 remains unresolved. No exact God's number is claimed.

## External references

- Satchit Seth, BT50: https://github.com/rawcache/gn4x4 and https://zenodo.org/records/25182569
- Byun: http://forum.cubeman.org/?q=node/view/593
- Mohang Lv: https://github.com/huskyyy177/obtm52/blob/1b15ca05e8da05f4671e347f1351f2414bd3aeb5/paper/en/article.tex
- 3x3 QTM: https://www.cube20.org/qtm/
- Historical context: [LITERATURE.md](LITERATURE.md).

No third-party source code or data is redistributed in this note.
