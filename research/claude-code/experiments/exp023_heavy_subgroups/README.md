# CLAUDE_EXP_023 — Heavy subgroups; Repair B refuted on all σ-fixed corner fibres

Theory: `proofs/CLAUDE_PROOF_004_heavy_subgroups.md`. Astra published the refutation first (ASTRA_VII_001); this is an
independent derivation and count. All counts at OBTM cost ≤ 35.

| program | what it does | output |
|---|---|---|
| `spike2.py` | exact word counts of the block subgroup J (2×2×2 group) for all states; min over the 162 σ-fixed corner states | `output/spike2.txt` |
| `check444.py` | independent check in the full model that the 162 elements x_q are σ-fixed (wings, labelled centres, corners) | `output/check444.out` |
| `axissub.py` | exact number of words that keep the centre axes; class-projected mean over T_q | `output/axissub.out` |
| `heavy_l2.py` | exact lower bounds for the L² norm of the word density on quotients, from heavy classes | `output/heavy_l2.txt` |
| `tqproj2.py`, `tqtop.py` | exact T_q-averages of N_35/ρ on the four- and eight-piece colouring spaces (tables from EXP_025) | `output/tqproj2.out`, `output/tqtop.out` |
| `tq.py`, `tq2.py`, `tq3.py`, `tqcc2.py` | pair-model estimates of the T_q-average (HEURISTIC, superseded by the exact counts) | in this file |

**Main result (COMPUTATIONALLY CERTIFIED + elementary proof).** N_35(x_q) ≥ 842,106,562,627,745,969,280 for each of the 162
fibres, against 3|T_q| = 364,485,196,051,200.

**Projections (exact recursion, floating point).**

| space | classes | T_q-average of N_35/ρ | times ρ |
|---|---|---|---|
| four centres of one colour | 10,626 | 1.00683 | 2.2725 |
| eight centres of one axis | 735,471 | **1.37253** | **3.0980** |
| eight wings with \|y\| = 1 | 735,471 | 1.01409 | 2.2889 |
| centres by axis, axis-preserving words only (lower bound) | 9.47·10⁹ | ≥ 76.9 | ≥ 173.5 |

**Pair-model estimates before the exact counts (HEURISTIC).** Joint wing–centre–corner pair terms give a T_q-average of e^L
between 1.42 and 1.51, that is 3.2 to 3.4 words per position. The ≤ 2-body projection alone gives 1.153 (2.60). The
wing–centre terms contribute a factor of 1.038, almost only through their variance. The exact spaces show that such
models miss the heavy classes completely.

Run times: under one minute each, on one or two cores. `spike2.py` needs `head2.py`, the first part of
`exp021_fixed_point_fibres/cube2.py` up to the transition table.
