# CLAUDE_BARRIER_001 — Why covering-word counting stalls at OBTM 35 and BTM 30

Status: **ANALYSIS.**
* §1 is THEOREM-level and elementary.
* §2 is COMPUTATIONALLY CERTIFIED (exact) or EXPERIMENTAL EVIDENCE (sampling), as
  marked.
* §3 is a HEURISTIC model; it is CONJECTURE, not proof.

Nothing here proves that OBTM ≥ 36 or BTM ≥ 31 cannot be proved. The note explains
which quantity a counting proof would have to control. It gives evidence that the
methods tried so far cannot control it.

Whether some other finite-state refinement could is **OPEN**. The evidence concerns
relations of weight ≤ 8 (labeled) and ≤ 6 (colour), together with the random-coset
heuristic.

> **Round 4 revision (2026-12-25).** The wording was audited (CLAUDE_AUDIT_003).
> * The precise scope is in CLAUDE_BARRIER_002 §1: proven limitations, conditional
>   limitations, and what is not ruled out.
> * The moment and multiplicity theory is in CLAUDE_PROOF_003.
> * An exact toy shows that the random-coset model of §3 *underestimates* the uncovered
>   fraction, by factors of 2.4–250 (CLAUDE_EXP_012). The §3 figures are model figures
>   with unknown error.

Written 2026-12-24 (session 3). Inputs: EXP_004, EXP_006, EXP_007, EXP_009 and
EXP_010.

## Setting

* `G` is the labeled anchored group. Its order is
  `|G| = 3674160 · 24! · 24!/2`, because labeled centre parity equals corner parity.
* `H ≤ G` is the colour stabiliser of the solved state: centre permutations within
  colours, of even total parity. Its order is `|H| = (4!)^6/2 = 95,551,488`.
* Positions are the cosets `H·g`, and `N = |G|/|H|`.
* `B_G(D)` is the labeled ball and `λ` the alternating-word growth: OBTM 20.7305,
  BTM 38.2510.
* `log_λ N = 34.84` (OBTM) and `28.98` (BTM). For the BTM corner fiber,
  `log_λ F = 24.83`.

## 1. What a counting certificate must beat (exact)

**(1a) Labeled relations.** A certificate that removes words only by relations valid
in `G` must keep at least one word for every element of the labeled ball. Examples are
corner or wing-sign fibers, or forbidden factors of any weight (CLAUDE_PROOF_001).
So in any fiber `φ⁻¹(u)` it keeps at least `|B_G(D) ∩ φ⁻¹(u)|` words. It can prove
`D+1` only if this number is below the fiber size.

**(1b) Colour relations.** Two least words `y, z` give the same position iff
`ev(y)ev(z)⁻¹ ∈ H`. A local version replaces a factor `x` by `x'` inside a word.
This is valid exactly when the colouring `c` reached just before the factor is
constant on the cycles of `σ(x, x')`, the centre permutation separating them (EXP_010
README). In the solved context (`c` solved) this is the prefix rule of
CLAUDE_PROOF_001.

**(1c) Exact upper bounds already proved (EXP_006).**
* `|B_G(35)| ≤ 2.050926·N` (OBTM): the number of words free of the 167,477 minimal
  reducible factors of weight ≤ 6, an exact integer.
* `|B_G(30)| ≤ 44.768965·N` (BTM): the same with weight ≤ 5.

These are upper bounds. No useful lower bound on `|B_G(D)|` is known.

## 2. Measurements

### 2.1 Labeled relation densities (CONJ_003/004)

The density is `r_w/λ^w` for minimal reducible words of weight `w`. In EXP_006 the
growth rate fell by about half the added density.

| OBTM w | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|
| density | 0.034% | 0.122% | 0.243% | 0.199% | 0.093% (±4%) | 0.047% (±4%) |
| source | exact | exact | exact | exact | EXP_009 A | EXP_009 B |

| BTM w | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|
| density | 0.205% | 0.413% | 0.628% | 0.595% | 0.305% (±2%) | 0.149% (±3.4%) |
| source | exact | exact | exact | exact | EXP_009 A | EXP_009 B |

OBTM 36 needs about 2.0 percentage points of further growth reduction beyond weight
6. Since the growth rate falls by about half the density, that means about 4% of
additional density. BTM 31 needs about 9.2 points, that is about 18%.

### 2.2 Colour relations in the solved context (prefix rule)

The fraction of the labeled sphere of weight `w` that is visibly redundant,
`(g_w − vis_w)/g_w`:

| OBTM w | 5 | 6 | 7 | 8 |
|---|---|---|---|---|
| fraction | 1.60·10⁻⁴ | 4.73·10⁻⁴ | 8.4·10⁻⁴ | 1.06·10⁻³ |
| source | exact | exact | EXP_009 | EXP_009 |

| BTM w | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|
| fraction | 2.32·10⁻³ | 6.11·10⁻³ | 1.03·10⁻² | 1.42·10⁻² | 1.77·10⁻² |
| source | exact | exact | exact | EXP_009 | EXP_009 |

The prefix rule removes at most these fractions once, so its effect is a factor
of about `1 − 10⁻³` (OBTM) or `1 − few·10⁻²` (BTM). The certificates need factors of
2.05 (OBTM) and about 13–18 (BTM).

### 2.3 Colour relations in a random context (interior rule, EXP_010)

The density is `Σ_y min(1, Σ_z P_mono(σ_yz))/λ^w`, over least `y` of weight `w` and
earlier `z` with equal corners and wings. "fl" restricts to pairs differing in both
the first and the last syllable.

| OBTM w | 4 | 5 | 6 |
|---|---|---|---|
| all pairs | 8.4·10⁻⁷ | 4.4·10⁻⁶ | 1.03·10⁻⁵ |
| fl | 8.4·10⁻⁷ | 3.1·10⁻⁶ | 4.3·10⁻⁶ |

| BTM w | 3 | 4 | 5 |
|---|---|---|---|
| all pairs | 8.8·10⁻⁵ | 2.1·10⁻⁴ | 3.9·10⁻⁴ |
| fl | 6.8·10⁻⁵ | 7.7·10⁻⁵ | 1.2·10⁻⁴ |

There are many classes of least words with equal corners and wings: 1.4 million at
OBTM weight 6, and 15.2 million with 2.27·10⁹ pairs at BTM weight 5. But the centre
permutations separating them are mostly products of long cycles (BTM: 9², 7², 5²3²,
11², …). A colouring with 4 centres of each colour can never be constant on a cycle
longer than 4. The short types (two 3-cycles, four 2-cycles) have `P_mono` = 1.8·10⁻⁴
and 3.4·10⁻⁴. Even an oracle that knew the current colouring could therefore prune only
a negligible fraction of interior factors of weight ≤ W (FA_006).

## 3. Heuristic: where the decisive coincidences are

**Random-coset model (heuristic).** Assume that `B_G(D)`, inside a corner fiber,
meets the `H`-cosets like a uniformly random subset of the same size. Then the
positions within distance `D` number about `N(1 − e^{−|B_G(D)|/N})`, or per fiber
`F(1 − e^{−|B_G(D) ∩ fiber|/F})`.

| case | labeled count | uncovered fraction | uncovered positions |
|---|---|---|---|
| OBTM D = 35 | ≈ 2.0·N (CONJ_003; bound 2.05·N) | ≈ 0.13 | ≈ 10⁴⁵ |
| OBTM D = 36 | ≈ 41·N | ≈ 10⁻¹⁸ | ≈ 10²⁸ |
| BTM D = 30, best fiber | ≈ 12.5·F (EXP_009 extrapolation; EXP_011: hard fibers slightly more) to 17.8·F | ≈ 4·10⁻⁶ to 2·10⁻⁸ | 10³¹ to 10³³ |
| BTM D = 31, best fiber | ≈ 490·F | ≈ 10⁻²¹³ | none |

So the model predicts that both targets are **true**. It even predicts an OBTM
diameter of about 37 and a BTM diameter of about 31. These predictions are
CLAUDE_CONJ_005.

In the model, counting certificates cannot certify them, for these reasons
(HEURISTIC).

* **Which coincidences matter.** In the model, the coincident pairs inside `B_G(D)`
  number about `|B_G(D)|²/(2N)` (a birthday count). This is of order `|B_G(D)|`
  exactly when `|B_G(D)| ≈ N`, which happens at `D ≈ log_λ N`.
* **They are long.** For a typical coincident pair `(y, z)`, the element
  `ev(y)ev(z)⁻¹ ∈ H` is a generic element of length close to `2D`: `y` and `z` share no
  common prefix, suffix or factor.
* **Why short rules do not see them (heuristic).** In the model, such coincidences have
  span ≈ 2D (CLAUDE_PROOF_003, Lemma 4.2). So they are not instances of the short
  rewriting rules measured here.
  * Whether some *structured* family of long relations could be recognised by a finite
    automaton is OPEN. The failed short-relation experiments do not settle it.
  * §2.3 shows that the short coincidences are negligible.
* **Solved-context coincidences are a different, small effect.** They are structured
  (face-centre permutations). They do exist at small weight and exceed the random
  model there, but they grow slowly (§2.2). At OBTM weight 7 only 0.08% of the
  sphere is visibly redundant, while 51% would have to be by weight 35.

## 4. Consequences for this branch

1. Proving OBTM ≥ 36 by counting requires one of two things:
   * `|B_G(35)| < N`, which contradicts CONJ_003, whose evidence is strengthened by
     §2.1;
   * a certificate for global `H`-coincidences, for which no method is known.
   Corner-fiber methods do not help: the best corner fiber is within 0.4% of the mean,
   and the wing sign adds nothing (exact, EXP_007).

   *General form (elementary).* Let π map positions onto a set Q, and let `W_q` be
   the number of words of weight ≤ D whose position lies in `π⁻¹(q)`. Then

   `#{positions within D} ≤ Σ_q min(W_q, |π⁻¹(q)|)`.

   The right side is below N if and only if some fiber has `W_q < |π⁻¹(q)|`. With
   fibers of equal size, this needs `min_q W_q / mean_q W_q` below 1/2.05 (OBTM 35,
   pruned).

   *Heuristic.* In the corner quotient (diameter 11), the minimum is within 0.4% of
   the mean at depth 35, about 24 moves past the diameter. That suggests a relative
   deviation decaying by about 0.8 per move. A factor of 2 would then need a quotient
   whose diameter is within about 3–4 moves of 35, that is, with more than ~10⁴⁰
   states. No dynamic program can handle that, and finer quotients such as
   (corners, wings) are both too large and too well mixed.
   (CLAUDE_EXP_011 measures the analogous non-uniformity for BTM corner quotients.)
2. For BTM ≥ 31 the gap is a factor of about 13–18 even inside the best corner fiber.
   All labeled relations together are expected to give a factor of about 1.4
   (17.8·F → ≈ 12.5·F, extrapolated).
3. A search certificate for one position must examine every position within
   `35 − h_max` of it, by the adversary argument of CLAUDE_FA_007.
   * The best exact pattern-database maximum is `h_max = 11`, which gives about
     `5·10³¹` nodes for OBTM. That is infeasible.
   * An admissible heuristic worth about 25 near one far position would change this.
     None is known (FA_007).

**What would change this conclusion:**
* the measured relation densities rising again at weights ≥ 9;
* a structured family of long relations that a finite automaton can recognise;
* a new idea for certifying coset coincidences, such as an algebraic description of
  `H ∩ B_G(ℓ)` for `ℓ ≈ 30`.

The last item is the question posed in the peer discussion note (see
`EXPERIMENT_LOG.md`, session 3).
