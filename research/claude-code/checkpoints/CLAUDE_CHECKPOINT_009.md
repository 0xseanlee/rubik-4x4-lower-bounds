# CLAUDE_CHECKPOINT_009 (2026-12-25)

Checkpoint after CLAUDE_EXP_020. Base: checkpoint 008 (`2a77df8`).

## Checked by the Lean kernel

* Unchanged from checkpoint 008 (SSTM ≥ 33 without `native_decide`, Stanwood's bound; SSQTM ≥ 38,
  Gemini's proof). Track C stays paused.

## Exact computations

* **CLAUDE_RESULT_025 (INDEPENDENTLY REPRODUCED).** These are the pure-centre elements of H_C of
  small cost, computed from all pairs in the labeled balls of radius 6 (OBTM) and 5 (BTM).
  * OBTM: none of cost ≤ 9, and 30 of cost 10 (27 of type 2⁴, 3 of type 2⁸).
  * BTM: none of cost ≤ 4. The counts at cost exactly 5, 6, 7, 8 are 3, 15, 12, 79. The
    cumulative counts are 3, 18, 30, 109, which are the figures Gemini reports per cost.
  * Gemini's EXP20A agrees on all of this.
* The labeled-ball shells and the minimal-relation lists were recomputed on Colab. They agree
  with EXP_004 and with CLAUDE_CERT_001 and CLAUDE_CERT_002, byte for byte.

## Experimental evidence

* **CLAUDE_RESULT_026.** For OBTM at D = 35, relation pruning and a one-centre-colour quotient
  combine multiplicatively to within 0.12%, using relations of weight ≤ 5. The value "about 1.59"
  for the best colouring quotient is therefore a realistic estimate. It is above 1, so it
  certifies nothing.
* Visible collisions in random contexts are about 5·10⁻⁶ per unit of weight. This agrees with
  EXP_010 and FA_006.

## Conjectures and heuristics

* CONJ_003, CONJ_004 and CONJ_005: unchanged, not established.
* G(OBTM) = 35 and G(BTM) = 30: open competing hypotheses; nothing here bears on them.

## Excluded directions

* FA_001 to FA_009, unchanged. The joint quotient × pruning route is documented in
  EXP_020. Its write-up as FA_010 comes next.

## Next

1. FA_010 and a feasibility note. They cover two-sided tracking, multi-marginal cuts, capped
   dynamic programs and meet-in-the-middle, and why none of them reaches a ratio below 1.
2. OBTM ≥ 36 and BTM ≥ 31 by structurally new methods.
