# CLAUDE_EXP_017 — small corner coset spaces for BTM ≥ 30 and SSTM ≥ 33

**Status.**
* The certificates in Table 1 are COMPUTATIONALLY CERTIFIED: exact integers from an
  independent sticker model.
* The minimality statements in §3 are computations in double precision. The rounding error is
  far below the margins. They were reproduced with two programs on two subgroup enumerations, and
  their completeness rests on GAP's subgroup machinery. They are not proofs and are not checked
  in Lean.
* No new lower bound is claimed. BTM ≥ 30 and SSTM ≥ 33 were first announced by Lee
  (this repository, 17 December 2026); E. Stanwood gave the first complete Lean proofs (corrected 2026-12-28). This
  experiment only finds smaller quotients that prove them.

## 1. The question

E. Stanwood, *Lower bounds for God's number of the 4×4×4 cube* (22 December 2026), repository
`jamf999/rubik-4x4-gods-number-lower-bounds`, `main.tex` l. 1615–1616, open problem 3, verbatim:

> What is the smallest index of a subgroup H ≤ C for which H\C proves D_B ≥ 30, and what is the
> smallest one for D_S ≥ 33? By [ssec:small] the answers are at most 15309 and 76545.

Here `C` is the group of corner states (|C| = 3,674,160). By his definition (l. 950–951),
"the quotient H\C proves D_M > d if and only if the average of W_d over some coset Hσ is less
than F", where W_d(σ) counts the normalised words of cost ≤ d with corner state σ and
F = 24!·24!/4!⁶ is the number of positions per corner state.

Our ratio for a subgroup `H` is `min over x, z of Σ_{h∈H} W_d(x⁻¹hz) / (F·|H|)`. The set
`x⁻¹Hz` is the coset `H'σ` of the conjugate `H' = x⁻¹Hx` with `σ = x⁻¹z`, and conjugates have the
same index. So a ratio below 1 is exactly a certificate in Stanwood's sense. Free reference places
also appear in his remark (a) after `comp:families` (main.tex l. 1000: 0.9323 instead of 0.9536 for
15,309 classes).

## 2. Certificates (Table 1)

Exact integers from `exact_verify.py` (independent sticker model of EXP_015). Corner states are
written `r:d`, positions then twists.

| Metric, budget | Index | \|H\| | Structure of H | Min class count | Class population F·\|H\| | Ratio | x, z |
|---|---:|---:|---|---|---|---|---|
| BTM, 29 | **2,520** | 1,458 | P ≅ (C₃×C₃)⋊C₂ in A₇ on two triples {0,1,6}, {2,3,4}; T = sum-zero twists on each triple (dim 4) | 2808573464925444358741499352422160076920504 | 2936982873636865821378608720039116800000000 | **0.95627846** | 6540231:0000000, 5021346:0000000 |
| BTM, 29 | 2,520 | 1,458 | P ≅ S₃ (even lift) on {0,2,6} and {1,3}; T = kernel of one twist functional (dim 5) | 2913870731070670504511916298638122149358848 | (same) | 0.99213065 | 4361025:0000000, 4103265:0000000 |
| BTM, 29 | 5,040 | 729 | P = 3-cycle on {0,1,5}, dim T = 5 | 1439563603700322847073903717668621517137680 | 1468491436818432910689304360019558400000000 | 0.98030099 | 3602154:0000000, 3602514:0000000 |
| BTM, 29 | 5,670 | 648 | ((S₄×S₃)∩A₇) ⋉ sum-zero twists on {2,3,4} | 1085642949709503666813806269030989854369832 | 1305325721616384809501603875572940800000000 | 0.83170272 | 0125346:0000000, 0125436:0000000 |
| BTM, 29 | 8,505 | 432 | C₂≀S₃ on three pairs, one corner fixed; pair-constant zero-sum twists | 645162307434091635909753905588838952658252 | 870217147744256539667735917048627200000000 | 0.74138083 | 0235146:0022002, 0152364:2220000 |
| BTM, 29 | 11,340 | 324 | (A₄×C₃) ⋉ sum-zero twists on the 3-set | 542821474854751833406903134515494927184916 | 652662860808192404750801937786470400000000 | 0.83170272 | 0125436:0000000, 0125346:0000000 |
| SSTM, 32 | **8,505** | 432 | **P ≅ C₂×S₄ acting on six corners as the full symmetry group O_h on the faces of a cube** (corner 5 fixed); T of dim 2, basis (0,0,1,2,1,0,2), (1,1,0,2,0,0,2) | 832732585452014016193499174548831778947072 | 870217147744256539667735917048627200000000 | **0.95692505** | 0512346:2002002, 0231564:0100101 |
| SSTM, 32 | 17,010 | 216 | P ≅ C₂×A₄ (pyritohedral, index 2 in the previous P) (corner 5 fixed); T of dim 2, basis (0,0,1,2,2,0,1), (1,1,0,2,2,0,0) | 416366292726007008096749587274415889473536 | 435108573872128269833867958524313600000000 | 0.95692505 | 5012634:0101001, 0236451:2000022 |
| SSTM, 32 | 21,870 | 168 | **GL(3,2) on the 7 corners as the points of a Fano plane**, no twists (T = 0) | 319803259424585837239631890503276043567104 | 338417779678321987648563967741132800000000 | 0.94499544 | 0152436:0010212, 0123564:0010101 |

Stanwood's quotients, for comparison: 15,309 classes (colour type 5,2; BTM 0.9536, or 0.9323
with free reference places) and 76,545 classes (type 4,2,1; SSTM 0.9900). Both were reproduced
here in double precision (0.932328 for 15,309; and 1.009523 for his 5,103-class quotient with
S₆, which matches EXP_015).

**The SSTM quotients.** The smallest certificate, index 8,505, uses a permutation group of order 48
on six corners: C₂×S₄, the full symmetry group of the cube acting on its six faces. It fixes the
seventh corner and comes with a 2-dimensional twist subgroup. Its classes are 7!/48 = 105
arrangements times 3⁶/9 = 81 twist classes. The pyritohedral subgroup C₂×A₄ (index 17,010) gives
exactly the same ratio. The same type of group (C₂≀S₃ ≅ C₂×S₄ on three pairs) also gives a BTM
certificate of index 8,505. The subgroup of index 21,870 is a complement of the twist group: a copy of
GL(3,2) ≅ PSL(2,7) (order 168) acting on the seven non-anchored corners as on the points of a
Fano plane. GAP finds a single class of such complements, so up to conjugation it is the
twist-free group. A class of `H\C` records which of the 7!/168 = 30 Fano structures the corner
arrangement carries, together with all twists: 30 · 3⁶ = 21,870 classes. Stanwood's 76,545
classes are 105 colour patterns of type 4,2,1 times 3⁶.

## 3. Minimality scans

All subgroups of C of index below a bound were enumerated up to conjugacy, and the best ratio over
all start and target cosets was computed for each.

* **BTM ≥ 30: no subgroup of index below 2,520 certifies.** The 514 subgroups of index < 2,520
  (one or more per conjugacy class) all fail. The smallest ratios are 1.003960 (index 840 and
  1,680) and 1.03741 (index 1,260). Two subgroups of index 2,520 certify (Table 1). So the
  smallest index is **2,520**, as a double-precision computation, with a margin of 0.39% against
  a relative rounding error below 10⁻¹².
* **SSTM ≥ 33: no subgroup of index below 8,505 certifies.** All 1,531 subgroups of index
  < 8,505 fail, and the smallest ratio is 1.064623 (index 5,670), a margin of 6.5%. The first
  certificate in ascending order has index 8,505 (Table 1). So the smallest index is **8,505**, as
  a double-precision computation.
  * The enumeration was run twice with the same GAP program, once locally and once on Colab.
    Parts 0, 2 and 3 hold 1,220 subgroups below 8,505, part 1 (P ≠ 1) holds 310, and
    `trivialP.g` adds one (index 5,040, ratio 1.390957).
  * Both runs scanned all of them with `scan.cpp`. The distinct values (P, dim T, index, ratio)
    agree exactly:
    * parts 0, 2, 3: 880 values, MD5 9c72096612f9b47cc5b0811e591c421c;
    * part 1: 274 values, MD5 27afa39daa5fe0fb47854ac13ac9b6c3.
  * Colab stopped at the first hit in ascending order, index 8,505, with the same start and
    target as the local run. Locally, parts 0 and 2 were scanned up to 21,869. They give the
    hits 8,505 (part 2) and 17,010 (part 0), and nothing below 8,505.
  * The near miss at index 20,412 (P of order 60, T of dim 1) has exact ratio 1.00047253.
* Below index 5,670 (BTM), the scan was run twice:
  * `agg.cpp` on an earlier enumeration that lists every P-invariant twist subspace (1,535
    subgroups, with repetitions);
  * `scan.cpp` on the final enumeration (`subgroups.g`, orbit representatives).

  The 544 distinct values (P, dim T, index, ratio) with index < 3,780 agree exactly: the sorted
  lists have the same MD5, b37c13f1d3e8a24462dde34f627238a6.
* Subgroups with trivial permutation part have index 5,040·3ᵏ. They come from `trivialP.g` (one
  twist subspace per S₇-orbit) and are scanned separately.

## 4. Method

* `fullf.cpp`: W_d(σ) for every corner state σ, by the canonical-word recurrence (double
  precision; all terms non-negative).
* `common.g`, `subgroups.g` (GAP 4): for each of the 96 conjugacy classes of subgroups P of S₇,
  every P-invariant subspace T of the twist group K = 3⁶ up to N(P), and every complement of
  K/T in KP/T up to conjugacy (`ComplementClassesRepresentatives`). Each subgroup of C with
  π(H) = P and H ∩ K = T is conjugate to one of these. The list may contain repetitions, which
  only cost time. Options `PARTS`/`PART` split the work; `SKIPTRIVIAL` leaves out P = 1, which
  `trivialP.g` handles.
* `scan.cpp`: for each subgroup in ascending index, all start cosets (double coset
  representatives modulo the normaliser) and all target cosets; optional stop at the first hit.
  `agg.cpp`: the same without summing over T first (slower; cross-check).
* `exact_verify.py HFILE METRIC X Z`: exact integers for one subgroup, start and target, from the
  sticker model of EXP_015 (about 20 s). `analyze.py`: structure of a subgroup.
* Logs in `logs/`:
  * `res5670_btm.txt`: `agg` output for BTM, all subgroups below 5,670.
  * `agg_lt3780.txt`: the 544 BTM cross-check values.
  * `lscan_sstm_*.txt`: the local SSTM scans.
  * `l023_lt8505.txt`, `l1_lt8505.txt`: the SSTM cross-check values.
* Hit files: `hit2520_P50.txt`, `hit2520_P20.txt`, `hit5040.txt`, `hit3.txt` (5,670),
  `hit2.txt` (8,505), `hit1.txt` (11,340), `hit8505_sstm.txt`, `hit17010_sstm.txt`, `hit21870_sstm.txt`;
  `near20412_sstm.txt` (the SSTM near miss, exact ratio 1.00047253).

Compute: the BTM and SSTM scans ran locally (4 cores) and on the Colab High-RAM CPU runtime. Run times are minutes to about an hour per part.

## 5. Consequences

* **Open problem 3.** The bounds improve from 15,309 to **2,520** (BTM) and from 76,545 to
  **8,505** (SSTM). Both values are also the minima, by the computations above.
* **Open problem 4 (SSTM ≥ 33 in Lean without `native_decide`).** The Fano quotient is the
  convenient one here, because it has no twist subgroup and fits the existing packed layout.
  Stanwood's kernel evaluation
  (subsection `ssec:packed`, main.tex l. 1525–1550) packs 21 patterns × 729 twist codes into 21 natural numbers. The Fano
  quotient has the same shape, 30 patterns × 729 twist codes, so a kernel-only proof of
  SSTM ≥ 33 looks within reach. It needs about 1.4 times his BTM data and 32 instead of 29 steps.
  The formal repository's packed-`Nat` framework (`Rubik4x4/PackedNat.lean`, used for the
  5,103-class SSQTM proof) is the natural base. Stanwood's repository has no licence file, so his
  Lean code cannot be reused. This is not done yet (formalization/README.md).
* **New bounds.** None. Corner quotients cannot give BTM ≥ 31 or SSTM ≥ 34: even the full corner
  partition (3,674,160 classes) has ratio 17.84 and 17.91 there (Stanwood, `tab:joint`, main.tex l. 1180–1195).
