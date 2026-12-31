# FA_008 — Colouring coset spaces of computable size for OBTM 36

Status: **FAILED** for every coset space tried, the largest finished ones with 5.1·10⁷ classes.
The values are EXPERIMENTAL EVIDENCE (double-precision dynamic programs, CLAUDE_EXP_016).
The extrapolation in §3 is a CONJECTURE.

Session of 2026-12-25, after the owner's research-priority update (65% of effort on new
lower bounds, OBTM ≥ 36 first).

## 1. What was tried

The counting bound needs a class whose words of cost ≤ 35 are fewer than its positions.
That is, a relative density below 1/R₃₅ = 0.443, or a log density below −0.814.

The coset spaces tried are colourings of places: labelled or grouped wings, corner
positions, and centre colours grouped by face. Start and target are free. Two anchor
frames were used:

* the corner frame, where the corner sticker at (0,0,0) is fixed;
* a new **wing frame**, where the wing at (−3,−3,−1) is fixed.

Both frames are valid, because the rotations act simply transitively on corner stickers
and on wing places. Centre places cannot serve as an anchor.

The best values (ratio = R₃₅ · minimum density; < 1 would certify):

| Coset space | Classes | Ratio |
|---|---:|---:|
| opposite centre pair merged, corner frame | 735,471 | 1.9272 |
| the same, wing frame | 735,471 | 1.8723 |
| 2 labelled wings × one centre colour | 5,865,552 | 1.8500 |
| wing 0 × opposite pair, corner frame (Gemini's, reproduced) | 17,651,304 | **1.7639** |
| wing frame + one more wing × opposite pair | 16,915,833 | 1.8105 |
| centres x−, x+ and the rest as three colours, corner frame | 51,482,970 | 1.8120 |
| the same, wing frame | 51,482,970 | **1.7530** (best value known) |

The full table is in `experiments/exp016_frame_colourings/README.md`.

## 2. Why it fails (evidence)

* **Weak, quickly decaying signals.** In OBTM at d = 35, single pieces and pairs of pieces
  are nearly uniform:
  * corner–wing pair χ² is about 2.9·10⁻⁴;
  * wing–centre pair χ² is about 2.0·10⁻⁴;
  * centre–centre pair χ² is about 3.5·10⁻⁴;
  * corner–centre and corner–corner pairs are uniform to 10⁻⁵.

  The single-wing kernel has rank about 3, with singular values 0.275, 0.275 and 0.122.
* **Diminishing returns.** Each labelled wing adds about 0.75 times the log deficit of the
  previous one (−0.056, −0.049, −0.038, −0.027, −0.021).
* **Small cross terms.** Wing–centre cross terms are super-additive, about −0.004 per
  labelled wing and tracked centre. That is far too small at feasible sizes.
* **Short lower tail.** The log-density distribution over classes has a long upper tail
  (near-home classes) and a short lower tail. The minimum is barely below the 10⁻⁴
  quantile. A Gaussian extreme-value estimate overestimates the attainable deficit by a
  factor of 2 to 4, so large class counts do not by themselves produce deep minima.

## 3. Extrapolation (CONJECTURE)

A crude additive model fitted to these values first reaches −0.814 at 10 labelled wings × 12
tracked centres, roughly 2·10¹⁹ classes. This extrapolates far beyond the data. At the largest feasible size, about 4·10⁸ classes
in double precision on a 51 GB machine, the predicted ratio is near 1.6.

## 4. What this does not rule out

* Other coset spaces, such as non-colouring subgroups, and weight functions that are not
  indicators.
* Exact refinements of the moment route (PROOF_003).
* Structured long relations, and non-counting proofs.

Stanwood (2026) proves that quotient *groups* with fewer than 24! elements, and additive
weights of the form "corner state + one piece", fail for OBTM 36. FA_008 is the
corresponding heuristic statement for colouring coset spaces of computable size. His open
question 2 asks about such spaces, citing the corner state with two wings (2·10⁹ classes) and
with one centre colour (3.9·10¹⁰). Our values for the related but smaller spaces stay
above 1.76.

## 5. Decision

Scaling this family further is not justified by the evidence: a factor of 1.76 is still
missing, and each doubling of resources gains about 1–2%. OBTM ≥ 36 remains OPEN.
