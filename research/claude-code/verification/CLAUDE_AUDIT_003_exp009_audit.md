# CLAUDE_AUDIT_003 — Audit of the EXP_009 completeness arguments and of the barrier wording

Round 4, session 4 (2026-12-25). The owner asked: "Audit the completeness arguments in
EXP_009 and BARRIER_001."

## Status

* The code audit (§1) is a proof-style review by the same author. It is **not
  independent**.
* The ground-truth comparison (§2) is **COMPUTATIONALLY CERTIFIED** for the radii
  tested. It runs the same code at a smaller radius, so it is not an independent
  reproduction of the production numbers.
* The wording audit is §3.

## 1. Code audit of `experiments/exp009_shells_colour/ballx.cpp`

### 1.1 Exact table (radius W)

* Words are enumerated by weight, then length, then lexicographic order. Prefix ranges
  are merged, so each element and each position is first met at its ≺-least word
  (≺ = weight, length, lex).
* Every element of weight ≤ W is stored in `G` with its least word.
* Every position of weight ≤ W is stored in `V` with its least word. The enumeration
  order is the same.
* The keys are complete invariants:
  * corner permutation and twists, wing permutation, and the labeled centre
    permutation for `G`;
  * corners, wings and the centre colour string for `V`.

  The corner and wing sticker assignments are checked to be functions of the key; the
  counter `consistency checks` is printed.
* Every lookup is verified by replaying the stored word and comparing the states:
  * full equality for `G`;
  * `visEq` for `V`.

  So a hit can never be false. A miss can never be false either, because the key is a
  deterministic function of the state.

### 1.2 `isLeast(y)`, for weight ≤ W+2 (sound and complete)

Let `y` have weight `w ∈ {W+1, W+2}`, and suppose `z ≺ y` evaluates to the same
element.

* **Weight ≤ W.** If `wt(z) ≤ W`, the element is stored, and the direct lookup finds it.
* **Weight W+1.** Otherwise `wt(z) ≥ W+1`. A strict factor of a least word is least
  (CLAUDE_PROOF_001), so take the least such `z`. Its first or last syllable can be
  peeled off to leave a stored word. The left peel looks up `a⁻¹g` and the right peel
  `g c⁻¹`. If `wt(z) = W+1`, peeling either end leaves weight ≤ W.
* **Weight W+2.** If `wt(z) = W+2 = wt(y)`, a peel of cost ≥ 2 leaves weight ≤ W. If both
  end syllables have cost 1, the double peel over cost-1 `a`, `c` applies.

Every witness found is replayed and must be strictly ≺ `y`. So the test is sound. The
case analysis covers every `z`, so it is complete.

### 1.3 `isVisLeast(y)`, for labeled-least `y` of weight ≤ VW+2 (sound and complete)

* Right multiplication is well defined on positions, so `Hg·c⁻¹` is a position.
* By Lemma B of CLAUDE_PROOF_001, prefixes of visibly least words are visibly least.
* So a visibly lesser word `z` for the position of `y` is found by peeling `z`'s last
  syllable, or its last two when the last has cost 1 and `wt(z) = VW+2`. In each case
  `V` holds the visibly least word of the remaining position.
* Witnesses are replayed and checked with `visEq`.

### 1.4 Sampling

* **Phase A.** It samples `(p, s)` uniformly, with weights `|range(W+1−k)|·(3 or 2)·s_k`.
* **Phase B.** It samples `(k, l)` strata, then `(a, m, c)` uniformly.

Each least word of length ≥ 3 has exactly one decomposition `a·m·c` with `m` least
(strict factors of least words are least). So the estimators are unbiased.

### 1.5 Findings

1. **Latent bug: word code length.** The guard allowed `W ≤ 7`. But phase B builds words
   of weight `W+2` with up to `W+2` syllables. At `W = 7` a word of length 9 would
   overflow the 8-syllable `uint64_t` code.
   * Production used OBTM `W = 6` and BTM `W = 5`, with lengths ≤ 8, so it is **not
     affected**.
   * Fixed: the guard is now `Wt ≤ 6`, with a comment.
2. **Small bias in validation runs only.** Phase B requires `|m| ≥ 1`, so it never samples
   least words of length 2 and weight `W+2`. Such words exist only when `W+2 ≤ 6`, the
   largest weight of two syllables.
   * OBTM `W = 4` misses at most 4374 of `g_6 ≈ 1.04·10⁸`, a relative 4·10⁻⁵.
   * BTM `W = 3` misses about 10³ of `g_5 ≈ 1.13·10⁸`, a relative 10⁻⁵.
   * Both are far below the sampling σ of those runs.
   * The exact tables show no minimal reducible word of length 2 at weight 6 (OBTM) or 5
     (BTM). So the minred estimates are unaffected. The −2.1σ deviation of the OBTM
     `W = 4` minred validation is therefore not explained by this; it remains judged a
     chance fluctuation.
   * Production (`W+2 ≥ 7`) is unaffected.
3. No other defect was found.

### 1.6 Regression check

The patched program (audit mode added, guard fixed) and the session-3 binary were both
run in normal mode: BTM `W = 3`, 20,000/20,000/5,000 samples, seed 7. The two outputs are
identical apart from timings, and the minred files are byte-identical.

## 2. Ground-truth comparison (new `AUDIT` mode of ballx.cpp)

**Method.** `ballx METRIC Wt Wt out NA NB 0 seed AUDIT` builds the exact tables to
weight `Wt+2`. It then runs the production tests with radius `Wt`: every lookup ignores
entries of weight `> Wt`.

The test candidates are:

* all, or a uniform sample, of phase-A candidates `y = p·s` at weight `Wt+1`;
* the same for phase-B candidates `y = a·m·c` at weight `Wt+2`.

For each candidate, three verdicts are compared with the truth read from the full
tables:

* least;
* visibly least, on truly least `y`;
* minimal reducible, on non-least `y`.

The audit also reports which code path produced each verdict.

| run | weight | candidates | tested | truth: least / visibly least / minred | mismatches (least / vis / minred) | code paths exercised |
|---|---|---|---|---|---|---|
| OBTM Wt = 3 | 4 | 243,432 | all | 243,152 / 243,152 / 226 | 0 / 0 / 0 | direct 21, left peel 259 |
| OBTM Wt = 3 | 5 | 5,037,876 | 300,000 uniform | 298,898 / 298,844 / 522 | 0 / 0 / 0 | direct 37, left 364, right 183, both ends 518; visible: 1 peel 10, 2 peels 44 |
| BTM Wt = 2 | 3 | 79,170 | all | 78,832 / 78,649 / 231 | 0 / 0 / 0 | direct 57, left 281; visible: direct 24, 1 peel 159 |
| BTM Wt = 2 | 4 | 3,017,088 | 200,000 uniform | 197,562 / 196,323 / 855 | 0 / 0 / 0 | direct 49, left 568, right 146, both ends 1675; visible: direct 16, 1 peel 302, 2 peels 921 |

* The exhaustive rows reproduce the exact shell counts:
  * OBTM: `g_4 = 243,152`;
  * BTM: `g_3 = 78,832` and `vis_3 = 78,649`.
* Outputs: `results/CLAUDE_AUDIT_003_OBTM_Wt3.txt` and
  `results/CLAUDE_AUDIT_003_BTM_Wt2.txt`.
* Regression logs: `results/CLAUDE_AUDIT_003_regression_{old,new}.txt`.
* An exhaustive OBTM weight-5 audit was started and then stopped. The two-peel visible
  test costs about 5,000 lookups per word, which made it about 3 CPU-hours. The 300,000
  sample replaced it. The partial log is kept as
  `results/CLAUDE_AUDIT_003_OBTM_Wt3_partial_exhaustive_w4.txt`.

**Scope.** The tests are radius-generic, so this audits the production code paths at
smaller radii. It does not re-derive the production estimates.

## 3. Wording audit: BARRIER_001, FA_006, CURRENT_STATE, OPEN_PROBLEMS, PROOF_LEDGER

The owner's rules for round 4 are:

* never describe CONJ_003, CONJ_004 or CONJ_005 as established;
* never treat failed short-relation experiments as proof about longer or structurally
  different relations;
* distinguish certificate limitations from limitations of all proofs.

| Location | Old wording (abridged) | Problem | New wording |
|---|---|---|---|
| BARRIER_001 intro | "no method tried so far, nor any finite-state refinement of them, can control it" | asserts something about untried refinements | evidence concerns weight ≤ 8 / ≤ 6 relations; other refinements OPEN |
| BARRIER_001 §3 | "The model also says why counting cannot certify them" | heuristic stated as fact | "In the model, … (HEURISTIC)" |
| BARRIER_001 §3 | "no forbidden-factor language or fiber DP can see them" | unproven universal claim | span ≈ 2D in the model; structured long families OPEN |
| BARRIER_001 §4.1 | "the OBTM walk is mixed at depth 35" | general claim from a corner-fiber measurement | "corner-fiber methods do not help (exact, EXP_007)" |
| BARRIER_001 §4.3 | "would have to exclude all ~10⁴⁵ words" | wrong: search with a heuristic prunes | adversary bound with `h_max = 11`, about 5·10³¹ nodes (FA_007) |
| FA_006 status and verdict | "can change … by at most a few percent"; "Do not retry with short relations" | extrapolation stated as a bound; scope missing | scoped to measured weights; marked as an extrapolation; longer colour coincidences not ruled out |
| OPEN_PROBLEMS OP-1/OP-2 | "search over about 10⁴⁵ words"; "no counting certificate can reach it" | as above | FA_007 numbers; "the certificate classes analysed here" |
| PROOF_LEDGER BARRIER_001 row | "cannot reach" | conclusion stated unconditionally | "Evidence that …", conditional |
| PROOF_LEDGER CONJ_005 row | — | — | adds the toy evidence that the model is quantitatively off |

The audit also checked the following:

* **BARRIER_001 §1.** (1a) is correct: every relation valid in `G` leaves at least one
  word per element. (1b) is correct; it is PROOF_003 Lemma 4.2. (1c) holds: these are
  exact upper bounds.
* **The §2 tables** carry their source labels: exact or EXP_009.
* **CURRENT_STATE (session 3)** said "Even all group relations together would not prove
  either target". It was replaced by the round-4 text, which calls CONJ_003/004
  conjectures.
