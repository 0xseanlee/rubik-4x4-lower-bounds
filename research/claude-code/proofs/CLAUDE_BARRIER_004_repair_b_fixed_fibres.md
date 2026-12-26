# CLAUDE_BARRIER_004 — Repair B (σ-fixed corner fibres): exact data, low-frequency test, certification barrier

> **Correction (2026-12-26, CLAUDE_PROOF_004).** Repair B is **false for all 162 σ-fixed corner states**. Every
> T_q contains an element x_q of the 2×2×2 block subgroup with N_35(x_q) ≥ 8.42·10²⁰, which is 2.31·10⁶ times
> 3|T_q|. The statements below that the d_cor ≥ 8 fibres are "not refuted" or "open", and the reading of the
> low-frequency evidence as favourable, are superseded. The exact data, Lemmas 1–4 and the certification barrier
> stand. Astra proved this first (ASTRA_VII_001, 05:54 UTC). Astra also corrected a miscount: there are 82 + 10 =
> **92** fibres with d_cor ≥ 10, not 98. The per-element spike bound of §2.2 is a true lower bound, but far from sharp.

Status:
* Repair B is **not refuted** for the 92 (earlier text: 98) σ-fixed corner fibres with d_cor ≥ 10. It is **refuted** for the
  5 fibres with d_cor ≤ 7, by exact counts.
* For the best fibres the low-frequency evidence is favourable. The heuristic bulk mean is ≈ 2.66 words per
  element against the threshold 3. This is EXPERIMENTAL EVIDENCE, not a proof.
* Certifying Repair B is equivalent to one exact class count in a coset space of 6.09·10³¹ classes. Every
  L²/spectral/Fourier route fails by a rigorous factor of ≥ 2.7·10¹⁵. So the hypothesis is **OPEN with no
  feasible proof route**.
* Nothing here gives a new lower bound. OBTM ≥ 36 stays OPEN.

Labels follow the project scheme. "THEOREM" means an elementary proof written out here, unreviewed and not
formalised. "COMPUTATIONALLY CERTIFIED" means one implementation with internal consistency checks, not
independently reproduced.

Code and outputs: `experiments/exp021_fixed_point_fibres/`.

Background:
* FA_011 (fixed-point certificates);
* the seminar with Gemini of 2026-12-25 (`seminars/2026-12-25_drive_seminar_gemini/`), which proposed Repair B
  and the experiments E2/E3 below.

## 1. Setting and exact reformulation

**Setting.**
* G is the labelled OBTM group in the anchored DBL frame; positions identify same-coloured centres.
* N = 7,401,196,841,564,901,869,874,093,974,498,574,336,000,000,000.
* L≤35 is the canonical OBTM language, |L≤35| = 1.6705·10⁴⁶, so ρ = 2.2571142498.
* σ is the rotation of order 3 about the DBL–URF diagonal. It cycles the axes, so it fixes no nonempty
  canonical word.
* K = Fix(σ) on positions: |K| = 162 · 264,539,520 · 459,270.

**Fibres.** π is the corner projection. For each of the 162 σ-fixed corner states q,

  T_q = K ∩ π⁻¹(q),  |T_q| = 264,539,520 · 459,270 = 121,495,065,350,400.

**Repair B (Gemini).** If Σ_{x∈T_q} N_35(x) < 3|T_q| for one q ≠ e, then OBTM ≥ 36.
* *Reason:* a σ-fixed x ≠ e that is reached has its words in free σ-orbits, so N_35(x) ∈ 3ℤ.
* The required enrichment of T_q over the uniform share is below 3/ρ = 1.329131.

**Lemma 1 (THEOREM).** Let K₀ = K ∩ ker π. Then K₀ ⊲ K and T_q = K₀x_q for any x_q ∈ T_q. Hence

  Σ_{x∈T_q} N_D(x) = #{w ∈ L≤D : K₀·ev(w) = K₀·x_q},

the word mass of one class of the Schreier coset space K₀\G. That space has N/|T_q| = 6.09·10³¹ classes.

*Proof.* π restricted to K is a homomorphism with kernel K₀, so K₀ ⊲ K. The fibre of this restricted map over q
is a coset of K₀ in K. Words act on the right, ev(wm) = ev(w)m, so the classes K₀g are well defined under the
moves. ∎

**Consequence.** Repair B is a coset (quotient) certificate in the sense of BARRIER_003. Its one extra ingredient
is the multiplicity boost 3 from σ: the class must have mass < 3·|class|, not < |class|. Any proof of the
hypothesis must therefore bound the mass of one class in a coset space of 6.1·10³¹ classes, or find some other
exact handle on it (§4).

## 2. Exact data

### 2.1 E2: census of σ-fixed positions of distance ≤ 12 (COMPUTATIONALLY CERTIFIED)

**Method (`e2.cpp`): Lang-map meet-in-the-middle.**
* For pullback states, s_{uv} = s_u∘s_v. The corner–wing part of uv is σ-fixed exactly when
  s_u⁻¹σ(s_u) = s_v σ(s_v)⁻¹.
* Both sides are enumerated over all canonical words of cost ≤ 6, hashed, sorted and merge-joined.
* Every hash match is confirmed on the exact key. Centre colours are then tested for σ-invariance.
* The distance of a found position is the minimum of cost(u) + cost(v).

**Exactness for d ≤ 12.** Every syllable of cost k is a product of k block moves on its axis. So a geodesic of
cost d ≤ 12 can be cut inside a syllable at cost min(d, 6). Both parts are canonical words of cost ≤ 6, so they
are enumerated. Conversely, every found pair gives an upper bound on the distance.

**Internal checks.**
* The U-side word counts equal A_m for m = 0..6 (1, 27, 567, 11745, 243486, 5047596, 104639202).
* Hash-only matches: 0.
* All 132,127,582 matched pairs are cw-fixed.
* σ(Q[a][j]) = Q[a+1][j] for all layer turns.
* The radius-5 census is identical under two deduplication implementations (`e2_w5.txt`).
* The C++ corner BFS gives the distances [1,0,0,0,2,2,0,1,18,46,82,10] for the 162 σ-fixed corner states.
  The independent Python model of E3a (§2.4) gives the same.
* Run: 4 min 06 s, 5.2 GB.

**Result: 1247 σ-fixed positions at distance ≤ 12.**

| d | 0 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|
| count | 1 | 2 | 2 | 1 | 1 | 22 | 64 | 183 | 118 | 853 |

**The corner-trivial fibre K₀** has counts 1, 1, 4, 25, 213 at d = 0, 6, 8, 10, 12. Its growth is about 2.9 per
unit of cost. That is below √λ ≈ 4.55, the decay rate of the per-element spike bound below, so spike sums are
dominated by the closest elements.

### 2.2 Rigorous lower bounds on the fibre masses (THEOREM given the census)

**Per-element bound.** For σ-fixed x ≠ e with d(x) ≤ d,

  N_35(x) ≥ Nlb(d) = 3 + 2(Zlb(35−d) − 1),
  Zlb(ℓ) = 1 + 6[ℓ ≥ 6] + 2 Σ_{m=1}^{⌊(ℓ−6)/2⌋} A_m.

*Reason:*
* Take the three distinct geodesics u, σu and σ²u.
* Extend each by the empty word, or by an identity word p(A₂B₂)³p⁻¹ or (A₂B₂)³ whose first axis differs from
  the geodesic's last axis. By axis symmetry, ⅔ of the nonempty ones qualify.
* The syllable sequence recovers the geodesic, so the extensions are distinct (FA_011 §3).

**Fibre bound.** Lower cumulative counts are the larger of two things:
* the exact census up to 12;
* translates x₀K₀ of the trivial fibre, from a closest x₀ ∈ T_q.

Abel summation against Nlb then gives a lower bound on the fibre mass (`spikes.py`).

| d_cor | parity | fibres | mass ≥ … × 3\|T_q\| | mass ≥ … × slack (3−ρ)\|T_q\| | verdict |
|---|---|---|---|---|---|
| 4 | 0 | 2 | 97.6 | 394 | **refuted** |
| 5 | 0 | 2 | 95.8 | 387 | **refuted** |
| 7 | 1 | 1 | 4.71 | 19.0 | **refuted** |
| 8 | 0/1 | 4/14 | 0.223–0.277 | 0.90–1.12 | not refuted; spikes alone use ≈ the whole heuristic slack |
| 9 | 0/1 | 18/28 | 0.223–0.704 | 0.90–2.84 | not refuted; heuristically failing |
| 10 | 0 | 46 | 0.0108–0.141 | 0.043–0.571 | open |
| 10 | 1 | 36 (Gemini's T_q\*) | 0.0108–0.0364 | 0.043–0.147 | open |
| 11 | 0/1 | 8/2 | 0.0108–0.0139 | 0.043–0.056 | open |

Going from radius 10 to radius 12 leaves the best fibres at 0.043 of the slack. It raises the worst odd
d_cor = 10 fibre from 0.043 to 0.147, because the d = 12 shell adds up to 18 elements to a fibre. The bound is
dominated by the nearest elements. For an odd d_cor = 10 fibre the nearest is its W-lift at d = 10, worth 1.08%
of the threshold (4.3% of the slack).

**Caveat.** The per-element bound counts only end-insertions of one relation family. The true N_35(x) of a
d = 10 element is larger by an unknown factor, plausibly 10–100. So the true spike share of the best fibres may
reach a large part of the slack. This is not measured.

### 2.3 E4: low-frequency projections at D = 35 (exact DP; EXPERIMENTAL EVIDENCE)

**Lemma 2 (THEOREM).** The uniform measure on T_q projects:
1. to the point q in the corner space;
2. to the uniform measure on the 70 σ-invariant classes of the centre space C(24,12), which records the 12
   centres coloured x+, y+ or z+;
3. to the uniform measure on the 70 σ-invariant classes of each wing space recording the slots of the 12 pieces
   of 4 chosen σ-orbits;
4. to the uniform measure on the 24 σ-equivariant classes of each space of one labelled wing σ-orbit
   (24·23·22 states).

*Proof sketch.*
* The σ-fixed centre colourings are C(8,4)·3⁸, uniformly over the 70 invariant 12-sets.
* The σ-fixed wing permutations form C₃ ≀ S₈. Its action on the 8 orbits is all of S₈, and it rotates each
  orbit freely.
* T_q is the full product of the σ-fixed wing and centre sets. ∎

**Quantity measured.** For a projection p and a class c, R_p(c) = mass_D(c) / (ρ·|c|). The T_q-average of R_p
equals the T_q-average of N_D/ρ if N_D were constant on p-fibres. It measures low-frequency enrichment only.

**Results** (`e4.cpp`, `e5.cpp`; canonical-word automaton DP in long double/double; every run's total mass
equals |L≤35| to 10⁻⁹ or better).

| Space (size) | T_q-average of R | Remarks |
|---|---|---|
| corners (3,674,160), q with d_cor = 10 | 0.99964 (0.99844–1.00288) | 82 states |
| corners, d_cor = 11 | 0.99960 (0.99758–1.00108) | 10 states |
| corners, trivial / d_cor = 4, 5, 7 | 1.0501 / 1.021 / 1.018 / 1.023 | not yet mixed near e |
| centres C(24,12) (2,704,156) | **1.13904** (min 0.9627, solved 3.1436) | all 8 centre σ-orbits jointly |
| wings, 4 unlabelled orbits (2,704,156), 8 choices | 0.9888–1.0019 | no enrichment |
| wings, 1 labelled orbit (12,144), 8 orbits | 1.0031–1.0090, mean 1.0043 | orbit 0 (near the anchor) 1.0090 |
| wings, labelled orbit 1 + unlabelled orbit 0 / 2 / 3 (16,151,520 each) | 1.01534 / 1.00766 / 1.00840 (168 classes) | products of the single labelled factors: 1.0128 / 1.0069 / 1.0069; pair excess +0.07% to +0.25% |

**Heuristic product for the best fibres** (independence assumed; HEURISTIC):

  ρ × 0.9976 (corner) × 1.1390 (centres) × 1.0043⁸ (wings, per orbit) ≈ 2.66 < 3,

that is, 0.885 of the threshold.

The wing pairs are slightly super-multiplicative. If an excess of about +0.1% compounded over all 28 orbit pairs,
the bulk would be ≈ 2.74, or 0.91 of the threshold. The second orbit in these pairs is unlabelled, so fully
labelled pairs could show more.

The spike lower bound (§2.2) takes another 0.011–0.036. That leaves a margin of roughly 5–10% for:
* the unknown spike factor;
* joint wing–centre modes;
* all higher-order structure.

**Consequence for the competing hypothesis G(OBTM) = 35 (HEURISTIC).**
* A reached σ-fixed x ≠ e has N_35(x)/3 ≥ 1 word orbits.
* If the orbit count on a far fibre were Poisson with the mean above, 0.885, then about e^{−0.885} ≈ 41% of
  such a fibre would lie beyond distance 35. That is about 5·10¹³ positions per fibre.
* The same model gives about 10% for ordinary positions (e^{−ρ}).
* This is heuristic evidence against G(OBTM) = 35, consistent with CONJ_005. It is not a proof.

**Comparison with Gemini's projection.** Gemini's EXP34 extrapolates a per-orbit +3% (super-compounding) to
≳ 1.82 for 16 orbits. The direct measurements disagree:
* all 8 centre orbits jointly give 1.139, against 1.031⁸ = 1.28 and more;
* single labelled wing orbits give ≈ +0.4%, not +3%.

The spaces differ, and Gemini's EXP34 space is not reproduced here, so this is not a contradiction of its
numbers. But it does not support the 16-orbit extrapolation. Both are heuristics about the same unmeasured joint
quantity.

### 2.4 E3a: exact calibration on the 2×2×2 (COMPUTATIONALLY CERTIFIED)

`cube2.py`:
* BFS over all 3,674,160 states with the DBL corner fixed;
* canonical-word DP for HTM and QTM;
* σ = the same diagonal rotation, |Fix(σ)| = 162.

**Distances of the σ-fixed states.**
* HTM: [1,0,0,0,2,2,0,1,18,46,82,10] at d = 0..11.
* QTM: [1,0,0,0,0,0,2,1,2,4,6,42,64,34,6] at d = 0..14.

σ-fixed states lie farther out than average: 6.2% are antipodes in HTM, against 0.072% of all states.

**Enrichment of Fix∖{e}** (mean words per element over ρ_D, for ρ_D ≥ 1):

| Metric | D: enrichment |
|---|---|
| HTM | 9: 1.90; 10: 1.78; 11: 1.45 |
| QTM | 10: 1.95; 11: 1.41; 12: 1.41; 13: 1.20; 14: 1.19 |

The three reflection-fixed sets (432 states each) are never depleted.

**Burnside beats counting by one on a real puzzle (THEOREM, exact integers).** In QTM at D = 10:
* |L≤10| = 5,345,068 > 3,674,160, so counting gives nothing at D = 10.
* But Σ_{x∈Fix∖e} N_10(x) = 456 < 3·161 = 483.
* Since N_10(x) ∈ 3ℤ for σ-fixed x ≠ e, some σ-fixed state has QTM distance ≥ 11.
* The true diameter is 14. 146 of the 161 states are unreached at D = 10.

So the mechanism is genuine. Small puzzles show that Fix∖{e} as a whole is enriched by 1.2–2.0. That is
consistent with FA_011's refutation of the whole-Fix version. On the 4×4×4, Repair B removes the near elements by
choosing far fibres. The remaining bulk enrichment is the measured 1.14–1.18.

## 3. Rigorous impossibility of L²/spectral certification

**Lemma 3 (integrality; THEOREM).** Let ρ = |L≤D|/N and θ = dist(ρ, ℤ). Then Σ_{x∈G} (N_D(x) − ρ)² ≥ θ²N.

*Proof.* Each N_D(x) is an integer, so |N_D(x) − ρ| ≥ θ. ∎

For OBTM at D = 35, θ = 0.25711.

**Corollary (THEOREM).** Any estimate of the form

  |Σ_{x∈T} N(x) − ρ|T|| ≤ ‖N − ρ‖₂ · ‖1_T‖₂

has error ≥ θ√(N|T|). This is Cauchy–Schwarz. Spectral-gap bounds, and Fourier or character sums bounded term by
term with Hilbert–Schmidt or operator norms, reduce to it. More generally, any certificate that uses only the L²
size of N − ρ is subject to this bound.
* For T = T_q, the error is ≥ 0.2571 · √(7.40·10⁴⁵ · 1.215·10¹⁴) = 2.44·10²⁹.
* The slack is (3−ρ)|T_q| = 9.03·10¹³.
* Short by a factor 2.7·10¹⁵.

Heuristically the true variance per element is ≈ ρ (Poisson), not θ². Suppose the exact mass of a structured
superset S ⊇ T were known. The Cauchy–Schwarz error inside S is then ≈ √(ρ|T||S|(1 − |T|/|S|)). That is below
the slack 0.743|T| only if |S| < 1.245|T|. **So in practice only an exact evaluation on T itself can
certify.**

**Twisted characters (THEOREM, standard).**
* ⟨μ, 1_{K₀x_q}⟩ depends only on the image of μ in ℂ[K₀\G].
* The Fourier transform of 1_{K₀x_q} lives on the irreducibles with K₀-fixed vectors, that is, on Ind_{K₀}^G 1.
* The twisted Lang walk y ↦ m⁻¹yσ(m) on the twisted class of e has 3.76·10²⁹ states.
* With the corner condition it is K₀\G again (FA_011 §4).

So character methods evaluate the same DP in another basis, with the same dimension 6.1·10³¹.

**Other reductions.**
* The symmetry group of the anchored language that fixes the DBL corner is C3v, of order 6. Inversion or
  reversal gives at most another factor 2. That leaves ≥ 5·10³⁰ classes.
* Meet-in-the-middle needs ≈ |L≤17.5| ≈ 10²³ words per side (BARRIER_002).

**Conclusion.** Proving Repair B for any fibre needs an exact count of the words landing in a set of density
1.6·10⁻³², or a genuinely new structural identity for that count. No such identity is known. A twisted-character
or spectral approach cannot supply it (Lemma 3).

## 4. Symmetry multiplicity in general (THEOREM), with BTM

**Lemma 4.** Let S be a group of cube symmetries that acts freely on the nonempty canonical words of OBTM or BTM.
Then |S| ≤ 3.

*Proof.*
* Take an element that fixes an axis as a set.
  * If it keeps the axis direction, it maps each layer to itself and fixes every half turn, so it fixes the
    one-syllable word R2.
  * If it reverses the direction, layer i goes to layer 3−i, and it fixes the BTM syllable R2 L2.
  * In the anchored OBTM language the symmetries fix the DBL corner. Those that fix an axis keep its
    direction.
* So every nonidentity element of S induces a 3-cycle on the axes.
* Then S → A₃ is injective. ∎

*Consequence.* Larger groups (for example O_h on BTM) guarantee multiplicity only on the words with trivial
stabiliser. Their fixed sets are tiny (8 BTM positions for O_h; corrected from 16, FA_011 §6), so a fixed-point certificate there reduces to
proving that specific positions are far, which is a search problem.

**BTM.**
* The best corner fibre carries 17.84 words per position at D = 30, against 59.26 on average (EXP_007).
* A multiplicity-3 certificate would need depletion below 3/17.84 = 0.17 on a σ-fixed sub-fibre.
* Fixed sets are never depleted in the calibrations above.
* So no symmetry-multiplicity certificate exists for BTM ≥ 31 in this framework. That is
  EXPERIMENTAL/HEURISTIC for the depletion, and THEOREM for the multiplicity cap.

## 5. Classification

| Item | Status |
|---|---|
| Repair B for d_cor ≤ 7 fibres (5) | FAILED (exact counts) |
| Repair B for d_cor = 8–9 fibres (64) | **FAILED** (PROOF_004); earlier entry: not refuted; spikes alone ≥ 0.9 of the heuristic slack, so heuristically failing |
| Repair B for d_cor ≥ 10 fibres (92; earlier text: 98) | **FAILED** (PROOF_004); earlier entry: OPEN; low-frequency evidence favourable (≈ 0.885 of threshold); spikes and higher modes unmeasured |
| Certification of Repair B | BARRIER: Lemma 1 (one class of 6.1·10³¹) and Lemma 3 (L² methods short by 2.7·10¹⁵) |
| Symmetry multiplicity > 3 (free) | impossible (Lemma 4) |
