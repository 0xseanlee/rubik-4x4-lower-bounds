# FA_015 — Joint exact counts of corners, wings and same-coloured centres (BTM 31)

Status: **FAILED** as a route to a certificate for BTM ≥ 31. Evidence: CLAUDE_EXP_030. BTM ≥ 31 stays OPEN.

Owner's directive of 2026-12-28 (verbatim): "回到普通六色 4×4×4，專攻 BTM ≥31，優先研究角塊、翼塊與同色中心塊的聯合精確計數證書。
不得依賴貼紙獨立標記".

## 1. The approach

Refine the coldest corner class by the positions of wings and by the colour pattern of the centres (six colours, identical
centres of a colour), count the canonical words of cost ≤ 30 exactly in each joint class, and look for a class with fewer words
than positions. The coldest corner class has 17.84381166 words per position, so the refinement must gain a factor 0.056
(0.074 after pruning by relations of weight ≤ 5).

## 2. What was found

| joint class | how | best words per position, or factor gained inside the coldest corner class |
|---|---|---|
| corner state alone | exact (EXP_007, reproduced) | 17.84381166 |
| corner state × slot of one wing (88,179,840 classes) | deterministic DP, float (EXP_030 §3) | **16.8535** (factor 0.9445); the same for every wing |
| q* × slots of two wings | Monte Carlo, 16·10⁶ words | factor ≈ 0.90, i.e. the product of the single factors |
| q* × one centre colour (10,626 patterns) | Monte Carlo, 24·10⁶ words | cold side within a few percent of 1; class sd 0.017 after removing the noise |
| q* × all wings and centres, smooth weights e^{−βE} from the pair model | replica exchange (EXP_030 §5) | ≈ 0.51 at KL 8.6 nats, ≈ 0.40 at KL 14.6 nats |
| needed | | 0.056 (0.074 with pruning) |

* Wing information combines nearly multiplicatively, at about 5.5% per tracked wing.
* Centre colours are almost flat in the coldest corner class.
* An apparent collapse of the weighted ratio at large β (R ≈ 10⁻³) is a sampling artefact. A uniform chain with the same block
  moves stalls in the same way (control in EXP_030 §5).

## 3. Why it fails

1. **Size.** Every class that can be counted exactly here is huge. The first joint table beyond one wing has 2.0·10⁹ classes
   (two wings) or 3.9·10¹⁰ (one centre colour). Each tracked piece gains only a few percent.
2. **No hidden structure at the pair level.** At the same concentration (KL), the best smooth joint weights do much worse than
   Poisson noise would: 0.40 against 0.053 at about 15 nats (EXP_030 §6). The positions that words of cost 30 miss, if any, look
   like Poisson zeros. A class certificate would have to resolve the corner class almost to single positions.
3. This agrees with the calibration of EXP_019 §3: on puzzles with known diameter, coset certificates fail by factors of 20–90 at
   budget G − 1, although far positions exist.

## 4. What this does not rule out

* BTM ≥ 31 itself. The heuristics favour it (EXP_030 §6; Stanwood's estimate of about 10³⁴ positions beyond 30).
* Certificates of another kind: an explicit far position with a proof of its distance (FA_007 estimates ≥ 1.7·10³⁰ search
  nodes with corner heuristics alone), or exact counting with a much stronger, structurally new reduction of the words.
* Joint classes that are not refinements of the corner state by wings and centre colours.

## 5. Do not repeat

* Larger exact joint tables of the same kind (corner × 2 wings, corner × centre colour) on bigger machines: the Monte Carlo
  values of §2 show that they would give about 16 and about 17 words per position.
* Pair-model weights at larger β with block-move samplers: they do not equilibrate.
