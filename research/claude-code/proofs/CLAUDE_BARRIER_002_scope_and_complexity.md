# CLAUDE_BARRIER_002 — Scope of the counting barrier, rigorous ball bounds, and meet-in-the-middle complexity

Round 4, session 4 (2026-12-25). Directions C (structured long relations,
meet-in-the-middle) and E (rigorous methodological barriers). This note supplements
CLAUDE_BARRIER_001.

Status:

* each statement is labeled THEOREM (proof given), ESTIMATE (an extrapolation from
  measured growth rates, not a bound) or HEURISTIC;
* none of it proves that OBTM ≥ 36 or BTM ≥ 31 is unprovable.

## 1. What exactly is limited

### 1.1 Proven

| Certificate class | Limitation | Status |
|---|---|---|
| Canonical-word counting, global or per corner fiber, with wing sign | needs factors 2.257 and 2.248 (OBTM 35); 59.3 and 17.8 (BTM 30) | THEOREM / exact (EXP_007) |
| Moment certificates using `S_1, S_2` and a cap `K` | best bound exactly `min(N, S_1 − 2S_2/K)` | THEOREM (PROOF_003 Thm 2) |
| Moment certificates using `S_1..S_r` | best bound is the LP value `V_r(K)` | THEOREM (PROOF_003 Thm 3) |
| Any certificate keeping ≥ 1 word per labeled element | must count `≥ \|B_G(D)\|`, inside every fiber | THEOREM (BARRIER_001 §1a) |

### 1.2 Conditional on conjectures

| Certificate class | Limitation | Condition |
|---|---|---|
| Labeled-relation pruning of any weight (global counting) | cannot reach OBTM 36 | CONJ_003: `\|B_G(35)\| > N` |
| The same with corner conditioning, for BTM 31 | cannot reach BTM 31 | CONJ_004 |
| Moment certificates of order ≤ 4 | fail, or have margin `O(1/K)` | the moments resemble the model inputs (CONJ_005), or the toy (EXP_012) |
| Short centre-colour relations (weight ≤ 6 or 5) | measured potential ≤ 4·10⁻⁴ per position | measured only for short factors (EXP_010) |

### 1.3 Not ruled out by anything in this branch

* **Structurally different long relations.** EXP_009/010 measured relations of weight
  ≤ 8 (labeled) and ≤ 6 (colour). The "random coset" picture of the decisive ones is a
  heuristic. Failed short-relation experiments are **not** a proof that every longer or
  structurally different family of relations is ineffective.
* **Certificates that are not counts.** Examples:
  * an explicit position with a distance certificate (FA_007 analyses the search route);
  * an algebraic invariant;
  * a description of `H ∩ B_G(70)`;
  * a covering family whose coset collisions are *forced* by structure. The relevant
    structure is not the collision moments; it is, for example, a family `W` closed under
    left multiplication by a subgroup `L ≤ H` with `|L|` large. In that case every
    multiplicity is a multiple of `|L|` (see §3.3).
* **A cleverer covering family.** CLAUDE_PROOF_001 lets the family be any set of words
  that contains a least word of every position. Only specific families were tried:
  canonical words, relation-pruned words and visible-prefix pruning.

## 2. Rigorous lower bounds on `|B_G(D)|`

A rigorous lower bound `|B_G(35)| > N` would make CONJ_003 a theorem. It would turn the
barrier for labeled-relation counting into a proof.

**Logical position.** Suppose the OBTM diameter were 35. Then every position has a lift
in `B_G(35)`, so `|B_G(35)| ≥ N`. Conversely, `|B_G(35)| < N` would prove OBTM ≥ 36.

So the weak form `|B_G(35)| ≥ N` is *implied by* "OBTM diameter = 35" and is open in both
directions. Proving it means controlling the same object as the target.

**Lemma 2.1 (quotient bound, THEOREM).** Let `Q` be a G-set with base point `q₀`, and let
`B_Q(D)` be the points within weighted distance `D` of `q₀`. Then `|B_G(D)| ≥ |B_Q(D)|`,
because `g ↦ q₀·g` maps `B_G(D)` onto `B_Q(D)`.

**Lemma 2.2 (product bound, THEOREM).** Let `Q`, `q₀` be as above and `K = Stab(q₀)`. Then

`|B_G(a+b)| ≥ |B_Q(a)| · |K ∩ B_G(b)|`.

*Proof.* For each `q ∈ B_Q(a)` choose `g_q ∈ B_G(a)` with `q₀·g_q = q`. The elements
`k·g_q`, for `k ∈ K ∩ B_G(b)`, lie in `B_G(a+b)`: concatenate a word for `k` with one for
`g_q`. They are pairwise distinct. If `k g_q = k' g_{q'}`, applying both sides to `q₀`
gives `q = q'`, hence `k = k'`. ∎

**What these give (ESTIMATE).** The largest quotients computed exactly in this branch
are listed in FA_007. They have at most `~10⁸` states, and `|B_Q(D)| ≤ |Q|`.

Iterating Lemma 2.2 along a chain works as follows:

* step 1: corners, giving a factor 3,674,160, all of it reached by `a = 11`;
* step 2: corner-fixing elements;
* step 3, and so on.

Each step pays a full eccentricity in weight, and gains at most the size of a
computable quotient. Reaching `N ≈ 7.4·10⁴⁵` needs about 20 such factors of `10⁸`, or
the equivalent. The total weight then far exceeds 35: the session-3 estimate was about 56.

**Other routes, for the record.**

* **Expansion and spectral-gap arguments** give growth factors below 2 per step. The true
  growth is about 20.7 per weight unit, and it comes from the many generators.
* **Second-moment arguments** (`|B| ≥ (#words)²/#coincident word pairs`) need an *upper*
  bound on coincident pairs of words, that is, on relations of length up to 70. That
  is as hard as the original problem.

**Conclusion.** No rigorous method available here proves `|B_G(35)| > N`. CONJ_003 remains
a conjecture. Correspondingly, "labeled relations cannot prove OBTM 36" remains a
conditional statement.

## 3. Structured long relations and meet-in-the-middle

### 3.1 Which long relations are structured (THEOREM, PROOF_003 Lemma 4.2)

A coincidence `π(ev y) = π(ev z)` with `y = p u q` and `z = p v q` is equivalent to
`ev(u)ev(v)^{-1} ∈ ev(p)^{-1} H ev(p)`.

* **Conjugated short relations** (`a·h·a^{-1}` with `h` short) are exactly the interior
  colour rule of EXP_010. EXP_010 measured all of them with `|u|, |v| ≤ 6` (OBTM) or
  `≤ 5` (BTM).
* **Labeled relations** (`ev u = ev v`) are the CONJ_003 territory, measured to weight 8.
* **What remains are coincidences with small `|p| + |q|`.** In the random model, the
  fraction of coincident pairs sharing a prefix of weight ≥ j decays like `λ^{−j}`. So
  the decisive coincidences have span ≈ 2D (HEURISTIC).

### 3.2 Cost of finding or counting generic coincidences (ESTIMATE)

The ball sizes use the exact `|B_G(6)| = 109,142,214` (OBTM) and
`|B_G(5)| = 116,203,097` (BTM). They are extrapolated with the measured shell ratios
20.65 and 37.8. They are estimates, not bounds.

| Task | OBTM | BTM |
|---|---|---|
| One half-ball for meet-in-the-middle (`\|B(17)\|`, `\|B(15)\|`) | ≈ 3·10²² elements | ≈ 6·10²³ |
| Exact `S_2` of radius-35 (or 30) words by splitting `w = a·b` | ≥ `\|B(17.5)\|²` ≈ 10⁴⁶ pair checks | ≈ 10⁴⁶ |
| Finding **one** generic coincidence by birthday search | ≈ `√N` ≈ 3·10²² position evaluations | ≈ `√N` ≈ 2·10²² |
| Coincidences predicted in `B_G(35)` (model) | ≈ 2N ≈ 1.5·10⁴⁶ pairs | — |

For scale: `10¹⁸` simple operations per CPU-year is generous, and the storage available
here is `10¹⁰`–`10¹¹` bytes.

* Every row is at least 10⁴ CPU-years.
* Enumeration is out of reach by more than 20 orders of magnitude.
* Even *sampling* generic coincidences at the relevant length is infeasible.
* So they can be studied only in toy models (EXP_012).

### 3.3 Symmetry and stabiliser constraints

* **Symmetry.** The anchored puzzle keeps only the symmetries that fix the anchor
  corner: 6 rotations and reflections, possibly 12 with inversion for elements, though
  inversion does not act on right cosets. A factor ≤ 12 is negligible against the gaps
  above.
* **Stabiliser constraint.** A coincidence forces equal corners and wings. This splits
  `B_G(35)` into about `2.3·10³⁰` classes of about `10¹⁶` elements each. Each class still
  needs its own coset census (HEURISTIC sizes).
* **Forced multiplicities by a subgroup (THEOREM + remark).** Let `L ≤ H`. Left
  multiplication by `L` preserves every coset `Hg`, and acts freely, with orbits of size
  `|L|`. So for any covering family `W`,

  `|R| ≤ #{L-orbits meeting W} ≤ |W|`.

  The gain over `|W|` comes exactly from pairs `w, ℓw ∈ W`, that is, from partners that
  differ by a **prefix** `ℓ ∈ H`. This is the visible-prefix rule of CLAUDE_PROOF_001 in
  another form. Its effect was measured exactly: BARRIER_001 §2.2 gives about 10⁻³ of the
  sphere for OBTM and a few 10⁻² for BTM.

  Forcing large `L`-multiplicities would need `ℓw` of weight ≤ D for most `w` and most
  `ℓ`. But `L ⊆ B_G(m)` with `m = max wt(ℓ)` gives `|L| ≤ |B_G(m)|`, and this is
  heuristically too small. So this route is no different from the prefix rule.

## 4. Summary for the owner's distinction

* **Proven limitations of particular certificates.** These are §1.1, PROOF_003 and the
  exact EXP_007 factors.
* **Conditional limitations.** These are §1.2. They depend on CONJ_003, CONJ_004 and
  CONJ_005, which remain conjectures. Nothing here upgrades them.
* **Not limitations of all proofs.** §1.3 lists what remains open. The heuristic
  prediction (CONJ_005, with the toy evidence of EXP_012 that its far-position figures
  are, if anything, low) is that **OBTM ≥ 36 and BTM ≥ 31 are true**. What is lacking
  is a certificate.
