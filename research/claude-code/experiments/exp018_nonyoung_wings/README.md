# CLAUDE_EXP_018 — non-colouring (non-Young) coset spaces of the wings for OBTM 36

**Status.** EXPERIMENTAL EVIDENCE (double-precision dynamic programs). No bound is claimed. The
direction FAILED (FA_009).

**Question.** In EXP_017, a non-Young subgroup of the corner group worked much better than any
colouring: GL(3,2) acting on the seven corners as on a Fano plane certifies SSTM ≥ 33 with
21,870 classes, while Stanwood's best colouring needs 76,545. Every OBTM coset space tried so far
(EXP_016) is a colouring, that is, a Young subgroup acting on piece labels. Do non-Young subgroups
acting on wing labels give stronger signals for OBTM at d = 35?

**Method.** `qwing.cpp` tracks k wings and takes their labels modulo a permutation group H on the
labels. A class is the set of k occupied places together with the H-orbit of the labelling. The
dynamic program is that of `qdp.cpp` (EXP_016), and it agrees with `qdp.cpp` on three test spaces
to all printed digits. Corners and centres are not tracked, and the corner frame is used. The
groups are compared at equal numbers of classes, i.e. equal |H|.

**Results** (`output.txt`; ratio = R₃₅ · minimum density, and a certificate needs < 1):

| k | Tracked wings | Classes | Young subgroup | Ratio | Non-Young subgroup(s) | Ratio |
|---:|---|---:|---|---:|---|---:|
| 4 | two dedges at the anchor | 63,756 | S₂×S₂ (partners unordered) | **1.9692** | C₄ / V₄ | 2.0695 / 2.0614 |
| 4 | | 31,878 | — | | D₄ (two forms) | 2.0614 – 2.0695 |
| 4 | | 21,252 | — | | A₄ | 2.0727 |
| 6 | three dedges at the anchor | 807,576 | S₅×S₁ | **2.0699** | PGL(2,5) | 2.0827 |
| 6 | | 2,018,940 | S₄×S₂ | **2.0286** | S₂≀S₃ (dedges as blocks) | 2.0637 |

**Findings.**
1. At equal size the Young subgroups win every comparison. The Fano effect of the corners does
   not carry over to the wings in OBTM.
   A plausible reason is that it came from the twist coordinates. The corner gains in EXP_017 all
   couple permutations with twists, and wings have no orientation.
2. **Dedge partners are almost interchangeable.** Making one dedge's two wings indistinguishable
   halves the classes and changes the ratio only from 1.93566 to 1.93650 (k = 4). So in larger
   colourings, partners can share a colour almost for free. This is a small efficiency gain, not a
   route to OBTM ≥ 36. The best ratio known stays 1.752962 (EXP_016, 51,482,970 classes), against
   the target < 1.

**Reproduce.** `g++ -O3 -march=native -fopenmp -o qwing qwing.cpp`, then for example
`./qwing gen_OBTM.txt 35 0 0 0 "0 1 2 4" "1 0 2 3;0 1 3 2"` with `gen_OBTM.txt` from EXP_016.
`k6.sh` runs the k = 6 table. Each run takes seconds to a few minutes on one core.
