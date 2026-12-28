# CLAUDE_EXP_030 — BTM ≥ 31: joint counts of corners, wings and same-coloured centres

Session of 2026-12-28. Owner's directive, verbatim:

> 停止 Supercube 延伸研究，保留 ≥35 的成果即可。回到普通六色 4×4×4，專攻 BTM ≥31，優先研究角塊、翼塊與同色中心塊的聯合精確計數證書。
> 不得依賴貼紙獨立標記；與 Gemini 的 OBTM ≥36 研究分工，SSQTM 繼續暫停。

Status:
* **No certificate. BTM ≥ 31 stays OPEN.** Failed approach recorded as FA_015.
* §3 (corner state × one wing) is a deterministic dynamic program in float32 with double accumulation. Its sums over the wing
  slot agree with the exact corner-only counts to a relative 2.6·10⁻⁷. COMPUTED (not in exact integers).
* §2 and §7 are double-precision versions of exact counts. COMPUTED.
* §4–§6 are Monte Carlo. EXPERIMENTAL EVIDENCE.
* Everything uses six-colour positions: the four centres of a colour are identical. No labelled stickers are used.

## 1. Setting

* Words: canonical BTM words (consecutive syllables on different axes, one syllable per axis), syllable costs as in EXP_007.
  Per axis, the syllables by cost and by the turn r of the far outer layer are: cost 1: 9 3 3 3; cost 2: 6 12 13 12; cost 3: 0 1 0 1.
* Positions: anchored at the DBL corner. Each of the 3,674,160 corner states carries F = 24!·24!/4!⁶ =
  2014391545704297545527166474649600000000 positions (all wing permutations times all centre colourings).
* A class certificate for BTM ≥ 31 is a set C of positions with fewer words of cost ≤ 30 than positions. The coldest corner
  states have 17.84381166 words per position (48 states; reproduced by `t0`). Within such a state a further factor 1/17.84 = 0.056
  is needed, or about 0.074 after pruning by relations of weight ≤ 5 (FA_010, EXP_011).
* q* below is corner state 310237 in this encoding, one of the 48 coldest. It has corner distance 11 in face turns.

## 2. Corner classes (reproduction)

`t0`: minimum 3.594442334197·10⁴⁰ words = 17.84381166 per position, reached by 48 states; mean 59.25537994.
Ranks of the per-state ratio: 1st–11th 17.8438; 101st 18.9475; 1001st 20.6669; 10⁴th 23.5091; 10⁵th 27.0966; 10⁶th 35.1460.

## 3. Corner state × slot of one wing (deterministic, 88,179,840 classes)

`cw WING 30 out.bin` tracks the corner state and the slot of one labelled wing; `cwan` reads the table.

| tracked wing (orbit under the anchor stabiliser) | minimum words per position |
|---|---:|
| 0, 2, 8 | 16.853504 |
| 1, 4, 12 | 16.853504 |
| 3, 6, 9, 10, 16, 18 | 16.853502 |
| 5, 7, 13, 14, 17, 20 | 16.853502 |
| 11, 19, 22 | 16.853502 |
| 15, 21, 23 | 16.853502 |

* All 24 wings give the same minimum. The whole-cube symmetry acts transitively on the wings, so this is expected.
* The minimum lies in a coldest corner state (17.843812) with the wing in a slot of density 0.9445.
* Ranks over all classes: 1st 16.8535; 11th 16.9102; 101st 17.1451; 1001st 17.8407; 10⁴th 19.4871; 10⁵th 22.2037.
* **Consequence (COMPUTED).** No class that depends only on the corner state and the slot of one wing has fewer than 16.85
  words per position at budget 30. One wing gains a factor 0.9445 against the 0.056 that is needed.
* Run time 21 s per wing, 6.4 GB.

The joint table with one centre colour would have 3,674,160 × 10,626 = 3.9·10¹⁰ classes (about 470 GB per layer array in
float). With two labelled wings it has 2.0·10⁹ classes. Neither fits in 15 GB; neither was computed.

## 4. Larger joint classes at q* (Monte Carlo)

`ctab` and `ctab2` sample words of cost exactly 30 whose corner state is q*. They are exact samples from that set, drawn by
backward sampling through the corner dynamic program (`sampw` in `c31.h`; 20,000 test samples all had cost 30 and corner state q*).
Words of cost ≤ 29 contribute 0.414793 of the 17.843812 words per position at q* (q* is also the coldest state at budget 29).

| joint class at q* | samples | result |
|---|---:|---|
| slot of one wing | 16·10⁶ | densities 0.946–1.131; matches §3 |
| slots of two wings (276 pairs × 552) | 16·10⁶ | minimum 0.879 (noise sd 0.006 per class, so about 0.90 after the bias of a minimum over 152,352 classes); product of the single minima 0.8955 |
| colour of one centre slot | 16·10⁶ | 0.999–1.002 |
| slots of the four centres of one colour (10,626 classes) | 24·10⁶ | sd of the class densities 0.027 against a noise sd of 0.021; minima 0.898–0.919 lie 4–5 noise sd below 1; maxima 1.21–1.26 |

* Wings combine nearly multiplicatively (0.90 ≈ 0.9445²).
* Centre colours are almost flat at q*. The cold side of one colour class is within a few percent of uniform; only warm classes stand out.

## 5. All pieces at once: weights from the pair model

E(x) is the sum of the log single densities at q* (from `ctab`) and all unconditional pair log ratios at budget 30
(wing–wing, wing–centre colour, centre colour–centre colour; `pairsB.py` and `energyB.py` of EXP_022). For g_β = e^{−βE},
`pt` estimates R(β) = E_words[g_β | q*] / E_uniform[g_β | q*] by replica exchange and thermodynamic integration.
KL is the divergence of the tilted uniform measure from the uniform measure in the class, i.e. how concentrated g_β is.

| β | KL (nats) | R in three runs of 12,000–14,000 sweeps |
|---:|---:|---|
| 3.8 | 0.5 | 0.823, 0.822, 0.820 |
| 11.4 | 3.3 | 0.648, 0.665, 0.641 |
| 21.8 | 8.6 | 0.506, 0.541, 0.485 |
| 34.6 | 16.1 | 0.252, 0.302, 0.223 |
| 49.4 | 25.5 | 0.027, 0.039, 0.020 |
| 64.0 | 35.1 | 0.0006, 0.0010, 0.0004 |

A longer run (60,000 sweeps, β ≤ 32, `pt32_long.txt`) gives R = 0.812 (β 3.9, KL 0.5), 0.638 (β 11.7, KL 3.4), 0.508 (β 22.4,
KL 8.9), 0.439 (β 28.7, KL 12.6) and 0.401 (β 32.0, KL 14.6).

**The values above β ≈ 30 are an artefact of the sampler, not evidence of a deficit.**
* On the word side the mean energy stops falling (−1.37 at β = 64 against −1.69 on the uniform side), and the acceptance is 3%.
  The word chain changes a window of the word, which moves 8–20 pieces at once.
* Control (`pt2`, `SYLMOVE=1`, output `ptS.txt`): the uniform chain with the same kind of block moves (inner-slice syllables
  applied on either side) stalls in the same way. At β = 64 its mean energy is −1.26 instead of −1.69, and it is not even
  in equilibrium at β = 0 (mean +0.15 instead of −0.04). The same chain with transpositions (`ptU.txt`) reproduces the
  runs above.

What remains reliable: the best smooth weight found gives R ≈ 0.40 at KL ≈ 15 nats, i.e. about 7 words per position in the
weighted class. A certificate needs less than 1.

## 6. Comparison with Poisson noise

If the 17.84 words per position fell on positions independently (random-coset model), the set of positions with at most k words
would be the best test set. With μ = 17.84381166: k = 5 has uniform mass 3.6·10⁻⁴ (KL 7.9 nats) and word/uniform ratio 0.26;
k = 4 has 9.5·10⁻⁵ (KL 9.3 nats) and 0.21; k = 1 has 3.4·10⁻⁷ (KL 14.9 nats) and 0.053. The pair-model weights do much worse at
the same concentration: 0.51 at 8.6 nats, 0.40 at 14.6 nats. So the positions that words of cost 30 miss, if any, are not singled
out by any smooth structure measured here. A class certificate would have to resolve the class almost down to single positions.
(HEURISTIC.)

The model of §5 also hints that the true word density varies smoothly between positions, which makes far positions more numerous
than the Poisson value e^{−17.84} ≈ 1.8·10⁻⁸ of the coldest class. This supports BTM ≥ 31 heuristically; it proves nothing.

## 7. By-product: positions beyond 29 (COMPUTED, double precision)

`frac`: at budget 29, 1,650,984 of the 3,674,160 corner states have fewer words than positions. A class with ratio r < 1 has at
least (1 − r)·F uncovered positions, so at least 7.84% of all positions need 30 or more block turns. At budget 28 the same sum
gives at least 96.06% (96.06525%; an earlier version printed the rounded 96.07%, corrected after the audit in ASTRA Checkpoint 010). These follow from the corner counts alone and are not new in kind.

## 8. Files

| file | purpose |
|---|---|
| `c31.h` | syllable tables, corner-state tables, corner dynamic program, backward word sampler, word evaluation (AVX-512) |
| `dump.py`, `modelB.py` | write `syl.bin`: cost, axis and slot permutations of wings, centres and corner stickers for the 189 syllables |
| `t0.cpp` | corner classes at budget 30, sampler self-test |
| `frac.cpp` | corner classes at budgets 27–30 and the uncovered-fraction bound |
| `cw.cpp`, `cwan.cpp` | §3 |
| `ctab.cpp`, `ctan.py`, `ctab2.cpp`, `pairs_c4.py` | §4 |
| `pt.cpp`, `pt2.cpp`, `ti.cpp` | §5 (`ti` is an earlier version without the corner condition) |
| `output/` | all outputs quoted here; `ann_*.txt` are annealing runs of the EXP_022 pair model over all pieces |

## 9. Reproduce

Needs g++ with OpenMP and AVX-512 (`-march=native` on a machine with AVX-512 VBMI), Python 3 with numpy and scipy, 7 GB RAM.
```
python3 dump.py                                       # syl.bin
for p in t0 frac cw cwan ctab ctab2 pt pt2; do g++ -O3 -march=native -fopenmp $p.cpp -o $p; done
./t0; ./frac
for w in 0 1 3 5 11 15; do ./cw $w 30 cw$w.bin; ./cwan cw$w.bin; done      # 21 s each
# §4 and §5 need energyBTM_D30.bin: in ../exp022_cold_set_statistics run `python3 pairsB.py 30` and `python3 energyB.py 30`
./ctab -1 16 1 ct_q0.bin; ./ctab2 24 3 c4_q0.bin; python3 pairs_c4.py ct_q0.bin c4_q0.bin
OMP_NUM_THREADS=2 ./pt ct_q0.bin 64 48 14000 11 WXCY       # one run of §5 (100 s)
SYLMOVE=1 OMP_NUM_THREADS=2 ./pt2 ct_q0.bin 64 48 12000 21 WXCY   # the control
```
Monte Carlo numbers change slightly with the seed; the exact and float numbers do not.
