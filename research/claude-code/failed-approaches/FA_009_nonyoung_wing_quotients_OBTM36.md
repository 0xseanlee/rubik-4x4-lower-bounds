# FA_009 — Non-colouring (non-Young) wing coset spaces for OBTM 36

Status: **FAILED.** EXPERIMENTAL EVIDENCE (CLAUDE_EXP_018, double precision).

**Idea.** For the corners, a non-Young subgroup did much better than any colouring: the Fano
GL(3,2) certifies SSTM ≥ 33 with 21,870 classes, against 76,545 (EXP_017). Perhaps non-Young
subgroups of the wing labels do the same for OBTM.

**Outcome.** At equal numbers of classes, Young subgroups beat every non-Young subgroup tried:
* C₄, V₄, D₄ and A₄ on 4 wings;
* PGL(2,5) and S₂≀S₃ on 6 wings.

For example, with 2,018,940 classes S₄×S₂ gives 2.0286 and S₂≀S₃ gives 2.0637.

**Why (heuristic).** The corner gains of EXP_017 couple permutations with twists. Wings have no
orientation, and a non-Young label group only merges classes whose counts differ.

**What is kept.** Making dedge partners indistinguishable costs almost nothing (1.93566 →
1.93650 at half the classes). Larger colourings can use this.

Do not extend this direction to more wings without a new reason.
