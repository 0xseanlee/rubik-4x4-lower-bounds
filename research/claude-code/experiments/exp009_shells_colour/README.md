# CLAUDE_EXP_009 and CLAUDE_EXP_010 — shells W+1 and W+2, and centre-colour relations

`ballx.cpp` is derived from `../exp004_labeled_ball/ball.cpp`. Its enumeration part is
unchanged, with one exception: the visible table also stores the visibly least word of
each position. The program rebuilds the exact labeled ball (weight ≤ W) and the
visible ball (weight ≤ VW = W). It then runs two analyses on them.

* **CLAUDE_EXP_009.** Exact-test sampling of the shells of weight W+1 and W+2:
  least words, minimal reducible words and visibly least words. It measures how fast
  the labeled relation density falls at OBTM weight 8 and BTM weight 7; CLAUDE_CONJ_003
  and CONJ_004 depend on this.
* **CLAUDE_EXP_010.** Centre-colour relation potential, requested by the owner
  as the BTM fallback direction. Two least words with the same corner and wing state
  differ only by a centre permutation σ. Such a pair gives the same *position*
  exactly when the current centre colouring is constant on the cycles of σ. The
  program measures how often that can happen.

## Definitions

`G` is the labeled group, `H` the colour stabiliser of the solved state, and the order
`≺` is (weight, length, lex), as in CLAUDE_PROOF_001.

* **Least word:** `y` is least if no `z ≺ y` has `ev(z) = ev(y)`.
* **Visibly least word:** `y` is visibly least if no `z ≺ y` reaches the same
  position from solved.
* **Minimal reducible word:** `y` is minimal reducible if it is not least but
  `y[1:]` and `y[:-1]` are least.

The ball stores every least word of weight ≤ W (table `G`) and, for every position at
distance ≤ W, its visibly least word (table `V`).

## Exact tests (CLAUDE_EXP_009)

**Lemma A** (CLAUDE_PROOF_001, Lemmas 1–2). Every factor of a least word is least.

**Lemma B.** Every prefix of a visibly least word is visibly least.

*Proof.* Suppose `z = u·v` is visibly least and some `u' ≺ u` reaches the same
position as `u`. Then `u'·v` reaches the position of `z`. Merge `u'·v` at the
junction (Lemma 2 of PROOF_001). The result has weight at most `wt(z)`. If no merge
happens, it is `≺ z` by Lemma 1. If a merge happens, the result is strictly shorter
at weight ≤ `wt(z)`, so again it is `≺ z`. This contradicts minimality. ∎

Visible equality is preserved under right multiplication only, which is why only
prefixes (not suffixes) are used for the visible test.

**Labeled test `isLeast(y)`**, for `wt(y) ≤ W+2`, with `g = ev(y)`:

1. Look up `g`. A hit returns the least word of `g`, and `y` is least iff that word
   is `y`. For `wt(y) ≤ W` this decides the question.
2. For every syllable `a`, look up `a⁻¹g`. A hit `m` gives the candidate `a·m`,
   provided `m` is non-empty and its first axis differs from the axis of `a`.
3. For every syllable `c`, look up `g c⁻¹`. A hit `m` gives the candidate `m·c`, with
   the same provisos.
4. Only if `wt(y) = W+2`: for every pair `a, c` of **weight-1** syllables, look up
   `a⁻¹ g c⁻¹` and form `a·m·c`, with alternation checked at both ends.

`y` is declared not least iff some candidate is `≺ y`. Each such witness is
re-evaluated and compared with `g` on all 96 stickers.

*Completeness.* Let `y` be not least, and let `z*` be the least word of `g`. Then
`z* ≺ y`, so `wt(z*) ≤ wt(y)`.

* If `wt(z*) ≤ W`, step 1 finds `g`.
* Otherwise `z*` has at least 3 syllables, since two syllables weigh at most 6 and
  any heavier two-syllable `z*` is caught by step 2.
* If `wt(z*) − wt(first) ≤ W`, then `z*[1:]` is least (Lemma A) and stored, so step
  2 rebuilds `z*` exactly. The symmetric case with the last syllable is step 3.
* Otherwise both end syllables weigh less than `wt(z*) − W ≤ 2`, so both have weight
  1. The middle then has weight ≤ W and step 4 rebuilds `z*`.

**Visible test `isVisLeast(y)`**, for `y` least with `wt(y) ≤ W+2`:

* Look up the position of `y`.
* Then peel one last syllable `c`.
* If `wt(y) = W+2`, also peel a second syllable `b` before a weight-1 last syllable
  `c`.

The candidates are `m·c` and `m·b·c`, where `m` is the stored visibly least word.

*Completeness.* Lemma B makes every prefix of the visibly least word `z*` stored. The
weight split is the same as above, applied to the last two syllables.

**Every table hit is verified.** The stored word is replayed and compared with the
query state: all 96 stickers for `G`, and corners, wings and centre colours for `V`.
Keys are computed read-only. A `(slot, piece)` pair never seen while building means
no stored state can be equal.

## Sampling (CLAUDE_EXP_009)

* **Phase A, weight W+1.** The space is `{(p, s)}`: `p` least of weight `W+1−wt(s)`,
  and `s` a syllable whose axis differs from the last axis of `p`. Its size is the
  candidate count `cand_{W+1}` of EXP_004. Each word whose longest proper prefix is
  least occurs exactly once.
* **Phase B, weight W+2.** The space is `{(a, m, c)}`: `m` least of weight
  `W+2−wt(a)−wt(c) ≥ 1`, with alternation at both ends. Its size is
  `Σ_{k,l} (2 s_k)(2 s_l) g_{W+2−k−l}`. Every least word, and every minimal
  reducible word, of weight W+2 has exactly one such decomposition. Its middle is
  least by Lemma A.
* Both phases sample uniformly, so `g = |space|·P(least)`, and likewise for minimal
  reducible and visibly redundant words. The reported errors are binomial standard
  errors.
* Each sample's random stream is seeded from (seed, sample index), so results do not
  depend on the thread count.

## Centre-colour pairs (CLAUDE_EXP_010)

* All least words of weight ≤ W are grouped by exact corner and wing state. Grouping
  uses a sort on a 37-bit hash; classes are then split by exact key equality and
  checked by replay.
* For each pair `z ≺ y` in a class, `σ` maps the source slot of each centre in `y`
  to that in `z`. From a context colouring `c`, `y` and `z` give the same colouring
  iff `c` is constant on the cycles of `σ`.
* `P_mono(σ)` is the exact probability of this for a uniformly random colouring
  (4 stickers of each of 6 colours). It equals the number of assignments of colours
  to the cycles that fill each colour exactly, divided by `24!/(4!)^6`
  (dynamic program, exact integers).
* **Solved context (exact check).** The number of `y` of weight `w` having a pair
  that preserves the solved colouring must equal `g_w − vis_w` of EXP_004. The
  program aborts otherwise.
* **Random context.** The program reports `Σ_y min(1, Σ_z P_mono)/λ^w` over all
  `z ≺ y` in the class, and again over pairs whose first and last syllables both
  differ. The second excludes pairs that are mere extensions of a shorter pair.
* By analogy with the labeled relations, a forbidden-factor density ρ lowers the
  growth rate by about ρ/2 (FA_004). This is the quantity to compare with the
  required reduction: OBTM 2.0%, BTM 9.2%.

## Validation (exact comparisons with EXP_004)

| run | quantity | estimate | exact | deviation |
|---|---|---:|---:|---:|
| BTM W=3, phase A | g_4 | 2991576 ± 607 | 2991581 | 0.0σ |
| | minred_4 | 13226 ± 446 | 13446 | −0.5σ |
| | vis_4 | 2972891 ± 802 | 2973289 | −0.5σ |
| BTM W=3, phase B | g_5 | 113086100 ± 36200 | 113130559 | −1.2σ |
| | minred_5 | 478900 ± 16600 | 486860 | −0.5σ |
| | g_5 − vis_5 | 1137800 ± 51000 | 1167108 | −0.6σ |
| OBTM W=4, phase A | g_5 | 5027911 ± 583 | 5027471 | +0.8σ |
| | minred_5 | 8344 ± 458 | 9305 | −2.1σ |
| | g_5 − vis_5 | 756 ± 138 | 804 | −0.3σ |
| OBTM W=4, phase B | g_6 | 103839800 ± 18800 | 103859254 | −1.0σ |
| | minred_6 | 170890 ± 9440 | 157943 | +1.4σ |
| | g_6 − vis_6 | 54351 ± 10700 | 49095 | +0.5σ |

The solved-colouring check of EXP_010 matched `g_w − vis_w` exactly in both runs.

## Code history

* The OBTM W = 6 production run used the first version of `ballx.cpp`, which scanned
  the colour classes single-threaded.
* BTM has much larger classes (up to 406 members at weight 4, about 10⁹ pairs at
  weight 5), so the scan was then parallelised and cycle types are keyed by a packed
  integer. The first BTM W = 5 run was stopped during its scan, and only the new
  version's run is reported.
* The new version reproduces the old version's EXP_010 rows exactly for OBTM W = 4
  and BTM W = 4. The sampling code is unchanged.

## Commands

```sh
g++ -O3 -march=native -fopenmp -std=c++17 ballx.cpp -o ballx
./ballx BTM 3 3 v3 200000 200000 50000 7      # validation (about 5 min)
./ballx OBTM 4 4 v4 200000 200000 50000 7     # validation (about 3 min)
./ballx OBTM 6 6 o6 1000000 2000000 150000    # production, about 12 GB
./ballx BTM 5 5 b5 1000000 800000 50000       # production, about 12.5 GB
```

The default seed is 20261224. The production outputs are in
`../../results/CLAUDE_EXP_009_010_*.txt`.

### Round 4 changes (session 4, 2026-12-25; CLAUDE_AUDIT_003)

* **Audit mode.** A trailing argument `AUDIT` builds the exact tables to `Wt+2`. It runs
  the tests with radius `Wt`, ignoring entries of weight `> Wt`, and compares each
  verdict with the ground truth. `NA` and `NB` are then sample sizes per phase; 0 means
  all candidates.
* `isLeast` and `isVisLeast` are now wrappers over `leastCode` and `visCode`, which
  report the path that found a witness. Their verdicts are unchanged.
* **Guard fixed.** The guard is now `Wt ≤ 6` (it was `W ≤ 7`). Phase B builds words of
  up to `Wt+2` syllables, and the word code holds 8.
* **Regression.** In normal mode the output is identical to the session-3 binary,
  checked on BTM W = 3 with seed 7.
