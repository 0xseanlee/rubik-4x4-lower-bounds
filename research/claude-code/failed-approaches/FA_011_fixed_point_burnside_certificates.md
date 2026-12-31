# FA_011 — Fixed-point (Burnside) certificates (OBTM 36; BTM 31)

Status:
* **FAILED** for all of Fix, for Fix∖{e}, for the parity-shifted set T_(1,1), and for every larger symmetry group.
* **FAILED** for Gemini's Repair B on all 162 σ-fixed corner fibres (CLAUDE_PROOF_004, 2026-12-26). Earlier entry: open, with no proof route.

Each statement below is labelled. The THEOREMs have elementary proofs written out here; they are not formalised and not independently reviewed, except where noted.

Source: the live seminar with Gemini of 2026-12-25 (`seminars/2026-12-25_drive_seminar_gemini/`). Gemini proposed the mechanism in its Drive note `BREAKTHROUGH_NOTE_GEMINI_C3_BURNSIDE_AND_DUAL_OW_2026-12-25.md` and in its seminar dispatches.

## 1. The proposal (Gemini)

**Setting.**
* Anchored DBL frame; N = 7,401,196,841,564,901,869,874,093,974,498,574,336,000,000,000 positions.
* The canonical OBTM language L: syllables are nonempty sets of moves on one axis at distinct block depths; consecutive syllables lie on different axes.
* The generating function is 1 + 3s/(1−2s) with s(t) = 9t + 27t² + 27t³.
* |L≤35| = 16,705,346,856,578,305,514,404,373,714,537,038,078,964,105,920, so ρ = 2.2571142498.

**The symmetry.** σ is the rotation of order 3 about the DBL–URF diagonal.
* σ cycles the axes, so it fixes no nonempty canonical word.
* Fix is the set of σ-fixed positions, |Fix| = 162 · 264,539,520 · 459,270 = 19,682,200,586,764,800.

**Conditional theorem (valid).** If diam ≤ 35, every x ∈ Fix∖{e} is reached by ≥ 3 distinct canonical words, so N_{≤35}(Fix) ≥ 3(|Fix|−1)+1.

The proposed "missing lemma" was N_{≤35}(Fix) < 3|Fix|, i.e. an enrichment below 3/ρ = 1.329131 over the uniform share. It would give diam ≥ 36.

## 2. The identity spike (CLAUDE_RESULT_027; THEOREM, exact integers)

**Relation.** For distinct axes a, b, let r_ab = (A₂B₂)³, where A₂ and B₂ are the anchored wide half turns. Then r_ab = e.
* *Proof:* wide turns move the 8 octants rigidly, as the 2×2×2 moves its cubies. On the 2×2×2, R2U2 is two disjoint corner 3-cycles without twist, so it has order 3.
* *Check:* `relcheck.py`, 64 cubies with orientation matrices, all 6 ordered pairs.
* r_ab is canonical, starts on a and ends on b. Gemini's EXP22A found the same relation as the 3 collisions at cost 3.

**Injection.** Let c be the third axis. For any canonical p of cost m ≥ 1 ending on c, the word p·r_ab·p⁻¹ is canonical, has cost 2m+6, and evaluates to e. The cost fixes m, and the syllable sequence then fixes (p, r_ab). Hence

  Z_{≤35}(e) ≥ 6 + 2·Σ_{m=1}^{14} A_m = 7,500,253,393,692,502,116,

where A_m is the number of canonical words of cost exactly m (A_14 = 3.569·10¹⁸).

So N_{≤35}(Fix) ≥ 7.5·10¹⁸ > 3(|Fix|−1)+1 = 5.905·10¹⁶, and R_C3(35) ≥ 168.8.

The missing lemma is **false**, whatever the diameter is. Gemini audited and accepted this in its seminar dispatches.

*Why quotient data showed 1.001.* The indicator of e has a flat Fourier transform, so the spike is spread evenly across the whole spectrum and is invisible in any small quotient.

## 3. Insertion bound and octant lifts (CLAUDE_RESULT_028; THEOREM)

**Insertion bound.** Let d(g) = d, and fix a geodesic v of g ending on axis a.
* Follow v by p·r_xy·p⁻¹, where p's first axis ≠ a; exactly ⅔ of A_m words qualify, by axis symmetry.
* Or follow v by r alone, with first axis ≠ a; 4 of the 6 ordered pairs qualify.

This gives distinct canonical words reaching g:

  N_{≤35}(g) ≥ S(d) := 4 + (4/3)·Σ_{m=1}^{⌊(29−d)/2⌋} A_m.

| d | 4–5 | 7 | 8–9 | 10–11 | 14 | 18 | 20 |
|---|---|---|---|---|---|---|---|
| S(d) | 1.163·10¹⁶ | 5.61·10¹⁴ | 2.71·10¹³ | 1.31·10¹² | 3.0·10⁹ | 7.1·10⁶ | 3.4·10⁵ |

(Gemini's EXP26A counted *conjugates* u g₀ u⁻¹. Those generally leave Fix, since u g₀ u⁻¹ is σ-fixed only if u⁻¹σ(u) ∈ C(g₀). The insertion family is the one that stays on g.)

**Octant-lift lemma.** W = ⟨Rw, Uw, Fw⟩ moves octants rigidly, so π_cor: W → G_cor is an isomorphism, and on corners Rw acts as R.
* Hence the lift g_W(q) of any corner state q has OBTM distance exactly d_cor(q): at least d_cor(q) by projection, at most by the wide word.
* σ maps W to W. So the lift of a σ-fixed q is σ-fixed.
* `wlift.py` enumerates wide-only canonical words to cost 6.
  * The new elements per cost are 9, 54, 321, 1847, 9992, 50136, the published 2×2×2 HTM distribution.
  * The σ-fixed new elements per cost are 0, 0, 0, 2, 2, 0.
  * This agrees with Gemini's EXP26A distances at d = 4, 5. Its counts for d = 7–11 (1, 18, 46, 82, 10) are REPORTED BASELINE, not reproduced here.

**Consequences** (`lifts.py`). Slack means (3 − ρ)·|set|.

| Set | Rigorous mass from lifts | Slack | Verdict |
|---|---|---|---|
| Fix∖{e} | ≥ 4.654·10¹⁶ from the 4 lifts at d = 4, 5; ≥ 4.895·10¹⁶ from all 161 | 1.462·10¹⁶ | The lemma would need the other 1.97·10¹⁶ fixed positions to average < 0.635 words each, against a mean of 2.257. **FAILED** (rigorous core, heuristic bulk) |
| T_(1,1) (odd corner and wing parity; for W-elements the wing parity equals the corner parity) | ≥ 1.748·10¹⁵ | 3.655·10¹⁵ | 48% of the slack. Near-dead |
| T_q\*, q\* one of the 36 odd σ-fixed corner states at d = 10 | 1.306·10¹² (one lift) | 9.026·10¹³ | 1.45%. Passes |

## 4. Lang-map reduction (CLAUDE_RESULT_029, part 1; THEOREM)

Let K = C_G(σ) in the labeled group, and L(g) = g⁻¹σ(g). Then g ∈ K ⟺ L(g) = e, and L(kg) = L(g), so L factors through K\G (3.76·10²⁹ cosets). Consequences:
* N(Fix) is the return count of the walk on K\G to its base point.
* For g ∉ K, the coset Kg contains no σ-fixed element, because σ(kg) = kg ⟺ σ(g) = g.
  * So Burnside improves a coset certificate only on the base class.
  * That class carries the spike.
* A DP certificate for any T ⊆ Fix needs a state space on which T is a union of classes, i.e. one that refines K\G.
* Marginal bounds combine to a minimum, not a product (BARRIER_003 Lemma 3).
* A Fourier certificate needs relative precision |T|/N; for T_q\* that is 1.6·10⁻³².

## 5. Partition triviality (CLAUDE_RESULT_029, part 2; THEOREM)

Let L≤D = ⊔ A_i be any partition by a word statistic. Then |B(D)| ≤ Σ|eval(A_i)| ≤ |L≤D|. A certificate needs collisions or confinement of some eval(A_i).

Gemini's exact tail counts are true, but they are not certificates:
* OBTM qt ≥ 25: 0.767249·N; wide ≥ 13: 0.828026·N.
* BTM min_qt ≥ 26: 0.394125·N; min_layer0 ≥ 21: 0.817156·N.

The position-level counterparts are d_qt, d_wide and d_L0. Each is a minimum over all words with one class of moves free, so it is constant on double cosets of a large subgroup. Their ranges are expected to be small: max d_L0 ≈ 11–14 (HEURISTIC, pending constructive upper bounds). The BTM-1 conditional theorems then have false hypotheses.

## 6. Other symmetries

| Symmetry | Why it fails |
|---|---|
| S₃ / C3v (order 6) | Free on canonical words of ≥ 2 syllables, but \|Fix\| ≈ 3.5·10⁵ and the spikes swamp it |
| O_h on BTM | \|Fix\| = 8 (corrected 2026-12-26 from 16; Gemini's EXP35 value, reproduced by `exp023/ohfix.py`); the multiplicity bound needs \|Fix\|(48 − 44.77) > spike, which is hopeless |
| Inversion w ↦ w⁻¹ | Multiplicity 2 < ρ; the words p·h·p⁻¹ are fixed; not defined on positions with identical centres |
| Central inversion of the cube (mirror through the centre and swap opposite colours; order 2, moves the anchor corner; added 2026-12-31, EXP_033) | \|Fix\| = 1.4435·10²⁴ is large, so the spike of the identity is negligible. But multiplicity 2 needs a density below 0.886, or 0.977 for pruned words (2.047 per position). The pair tables give about **1.62** on these positions, 1.59–1.62 in each of the four parity classes (EXPERIMENTAL EVIDENCE, pair level only): a contact that survives comes with its mirror image. In addition 1.522·10²⁵ words that are their own mirror image end there (exact count; all with even corner and wing parity) |

## 7. What remains open: Repair B (Gemini)

**Conditional theorem OBTM-1.** If P(eval ∈ T_q\*) < 1.329·|T_q\*|/N, then diam_OBTM ≥ 36. The implication is valid.

**Spikes.** The structured spikes checked so far are small (HEURISTIC):
* the W-lift: 1.45% of the slack;
* σ-fixed elements of the outer group O ≅ the 3×3×3 group, about 8·10³ per corner state at distance ≤ 20: ~1% of the slack.

A full census of σ-fixed elements of T_q\* with d ≤ 22 is missing (ML-2).

**The hypothesis itself** is OPEN.
* *Plausibly false:* Gemini's EXP25 shows a +3% enrichment on the non-start σ-fixed states of one centre orbit, and T_q\* fixes 16 such orbits.
* *No proof route if true:* §4.

**Update (after the seminar; EXP_021, CLAUDE_BARRIER_004).**
* ML-2 is done: the census of σ-fixed positions with d ≤ 12 has 1247 positions.
* Repair B is refuted for the 5 fibres with d_cor ≤ 7.
* For the d_cor ≥ 10 fibres it is not refuted, and the exact low-frequency projections are favourable
  (≈ 0.885 of the threshold, heuristic).
* Certification is one class count in a coset space of 6.1·10³¹ classes. L² methods miss by ≥ 2.7·10¹⁵.

## 8. Lessons

* A fixed-point certificate compares a rare set's word mass with a multiplicity.
* Every language with a short relation gives each short element a spike of order |L|^{1/2}·λ^{−ℓ/2}. This is a square-root law; λ ≈ 20.73 is the OBTM growth rate and ℓ the relation length.
* So the rare set must avoid all short elements *and* still be certified at its own density. The first is achievable (T_q\*); the second is not, by any known method.

**Update (2026-12-26, CLAUDE_PROOF_004). Repair B is refuted on all 162 fibres.**
* Every T_q contains an element of the 2×2×2 block subgroup J with N_35 ≥ 8.42·10²⁰, against 3|T_q| = 3.64·10¹⁴.
* The spike estimates of this section used only insertions next to a geodesic. They were too small by many orders
  of magnitude and are withdrawn, and so is the estimate "~1% of the slack" for the outer 3×3×3 subgroup.
