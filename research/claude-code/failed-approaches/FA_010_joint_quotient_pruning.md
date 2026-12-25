# FA_010 — Joint colouring quotient × relation pruning (OBTM 36; BTM 31)

Status: **FAILED** as a route to a certificate.
* The measurements are EXPERIMENTAL EVIDENCE (CLAUDE_EXP_020, double precision).
* The general statements are in CLAUDE_BARRIER_003, where each one is labelled.

Session of 2026-12-25, owner's priority override, point 1: "determine whether the heuristic
ratio of approximately 1.59 is rigorously attainable".

## 1. The question

The value "≈ 1.59" was the product of two separate results:
* the best colouring quotient for OBTM at D = 35, 1.752962 (wing frame, centres x−, x+ and the
  rest as three colours, 51,482,970 classes; EXP_016);
* the global factor of relation pruning with all minimal relations of weight ≤ 6, 0.908650
  (exact, EXP_006).

The product is 1.5928. This rests on two assumptions:
* pruning removes the same fraction of words in the best class as on average;
* the best class stays the same.

## 2. What was measured

`jointprune` (EXP_020) runs the exact dynamic program over (automaton state, class). The
quotient is one centre colour (10,626 classes), at OBTM D = 35:

| relations | joint best class | product of separate gains | joint / product |
|---|---:|---:|---:|
| weight ≤ 3 | 2.093202 | 2.092889 | 1.000149 |
| weight ≤ 4 | 2.052164 | 2.051200 | 1.000470 |
| weight ≤ 5 | 1.975715 | 1.973287 | 1.001230 |

* The gains multiply to within 0.12%.
* In the best class, pruning is slightly weaker than average, and that loss grows with the
  relation weight.
* EXP_011 found the same effect for BTM corner fibers, at about 1.5%.

## 3. Conclusions

1. **The 1.59 is a realistic estimate, not an underestimate.** Extrapolating the trend above, the
   joint value for the best colouring quotient with relations of weight ≤ 6 is about 1.59–1.60.
   That is above 1.
2. **It cannot be computed rigorously at full size here.** The joint program has
   1.23·10¹³ states per layer (98 TB in double precision) and needs four layers (BARRIER_003 §1).
   Even then it would certify nothing.
3. **Longer relations cannot close the gap.** Pruning by the whole labeled ball would at best
   take 2.0509·N down to about 2·N (CONJ_003), a further factor of about 0.975. That gives
   about 1.55.
4. **Other ways of combining the same information give nothing new** (BARRIER_003 §§1–3):
   * two-sided or multi-marginal tracking reduces to a single coset space;
   * independent marginals never beat the better quotient;
   * capping at class sizes does not bind before the last step.
5. **What would be needed.** The best class must hold at most 1/2.05 ≈ 0.49 of the mean density.
   The best colouring quotient reaches 0.777. In the random-coset model, fluctuations alone would
   need classes of about 300 positions (BARRIER_003 §4).

## 4. BTM ≥ 31

* The corner partition leaves 17.84 at D = 30.
* Pruning with weight ≤ 5 leaves about 0.755 of the words, globally (EXP_006). It is a little
  weaker in hard fibers (EXP_011). Together that is > 13.5.
* Colourings add almost nothing for BTM: one centre colour gives 58.1 against 59.26 (EXP_019).
* So the class needs a further structural deficit of about 0.074. That is far beyond any quotient
  measured.

## 5. What this does not rule out

* A quotient whose best class has a much stronger *structural* deficit than colourings. No
  candidate is known.
* Non-counting routes, such as an explicit far position with a distance certificate (FA_007).
* The truth of OBTM ≥ 36 or BTM ≥ 31. This failure concerns one family of certificates.
