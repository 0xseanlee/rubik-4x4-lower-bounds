# FA_006 — Centre-colour relations (owner's BTM fallback direction)

Status: **FAILED for short relations.** The measurements are exact (CLAUDE_EXP_010)
or validated sampling (CLAUDE_EXP_009). They cover colour relations of weight ≤ 6
(OBTM) and ≤ 5 (BTM).

The verdict "cannot bridge the gap" rests on a gap of three orders of magnitude for
these relations. Longer or structurally different colour coincidences were not measured
(round-4 wording audit, CLAUDE_AUDIT_003).

Session 3, 2026-12-24. The owner asked for this direction to be investigated once the
OBTM approach met a substantial barrier (CLAUDE_BARRIER_001).

## Idea

* Centres of one colour are indistinguishable. So two words can reach the same
  *position* without reaching the same labeled element.
* At the prefix this is the visible rule of CLAUDE_PROOF_001.
* In the interior, a factor `x` may be replaced by a lesser `x'` whenever the current
  colouring `c` is constant on the cycles of the centre permutation σ separating them
  (EXP_010 README). The least word reaching each position avoids all such replaceable
  factors, so the covering lemma remains valid.
* The open question was whether the coincidences are frequent enough to help.

## Measurements

The census covers every pair of least words of weight ≤ W with equal corners and
wings: OBTM W = 6 (1.4 million classes) and BTM W = 5 (15.2 million classes,
2.27·10⁹ pairs).

| | BTM w=2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|
| solved context: (g−vis)/g | 0 | 2.3·10⁻³ | 6.1·10⁻³ | 1.03·10⁻² | 1.42·10⁻² | 1.77·10⁻² |
| random context, all pairs | 2.1·10⁻⁵ | 8.8·10⁻⁵ | 2.1·10⁻⁴ | 3.9·10⁻⁴ | — | — |
| random context, pairs differing in first and last syllable | 2.1·10⁻⁵ | 6.8·10⁻⁵ | 7.7·10⁻⁵ | 1.2·10⁻⁴ | — | — |

| | OBTM w=4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|
| solved context: (g−vis)/g | 0 | 1.6·10⁻⁴ | 4.7·10⁻⁴ | 8.4·10⁻⁴ | 1.06·10⁻³ |
| random context, all pairs | 8.4·10⁻⁷ | 4.4·10⁻⁶ | 1.0·10⁻⁵ | — | — |
| random context, pairs differing in first and last syllable | 8.4·10⁻⁷ | 3.1·10⁻⁶ | 4.3·10⁻⁶ | — | — |

The random-context entries are `Σ_y min(1, Σ_z P_mono)/λ^w`, a density per syllable
position. To be useful they would have to reach about 18% (BTM 31) or 4% (OBTM 36),
since the growth rate falls by about half the density.

## Why it fails (mathematical explanation)

1. **What separates two short words with equal corners and wings.** The centre
   permutation is a product of cycles that move centres around slices.
   * BTM weight 5: the most frequent types are 9², 7², 5²3², 11², 6²2² and 8²2².
     Any cycle of length > 4 can never be monochromatic, because each colour has
     only 4 centres, so `P_mono = 0` for those.
   * The types with `P_mono > 0` are 3², 2⁴, 3⁴, 4²2², and a few others. They have
     `P_mono` ≈ 1.8·10⁻⁴, 3.4·10⁻⁴, 9·10⁻⁸ and 2·10⁻⁸ respectively.
   * Only the double transposition 2² has a large value, 1.75·10⁻²; it is rare (10⁴
     pairs at OBTM weight 6).
2. **The solved context is special.** Each face is one colour, so face-internal
   centre permutations are invisible there. This gives the prefix deficits above
   (0.2–1% for BTM).
   * They act once, at the start of the word, so they change the count by a factor
     of about `1 − 0.01`.
   * Their growth with weight is slowing: OBTM increments of 3.1, 3.7 and 2.2·10⁻⁴
     per weight.
3. **After a few syllables the colouring is effectively random**, and the
   interior coincidence density is ≤ 4·10⁻⁴ per position for BTM.
   * Even an oracle that knew the current colouring could lower the growth rate by
     only about 0.02%.
   * A real certificate would also have to track the colouring. That is a state
     space of `24!/(4!)^6 ≈ 3.2·10¹⁵`, far beyond any dynamic program.
4. **The coincidences that do collapse the labeled ball** (CLAUDE_BARRIER_001 §3)
   involve centre permutations of length about 2D. They are not local.

## Verdict

Short centre-colour relations, at the prefix or in the interior, are estimated to change
the BTM 30 count by a few percent at most. This is an extrapolation from the measured
densities. The best corner fiber needs a factor of about 13–18. For OBTM 36, which
needs a factor of 2.05, they are equally insufficient.

Retrying with short relations is not expected to help. Per the round-4 directive, no
new resources go here without new evidence.

This does **not** show that longer or structurally different colour coincidences are
ineffective. In the random-coset picture the decisive ones are generic and of length
about 2D, and no method certifies those (CLAUDE_PROOF_003; CLAUDE_BARRIER_002 §1.3).
