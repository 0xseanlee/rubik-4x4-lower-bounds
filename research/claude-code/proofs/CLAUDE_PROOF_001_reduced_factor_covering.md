# CLAUDE_PROOF_001 — Covering by words without reducible factors

Status: **THEOREM (elementary; written 2026-12-24 by the Claude branch; not yet
independently reviewed; not machine-checked).**
No novelty is claimed: this is the standard shortlex/“canonical sequence”
pruning argument (cf. the language of shortlex geodesics in automatic-group
theory, and sequence-canonicalization pruning used in cube searches). It is
recorded here because it is the rigorous foundation of the planned OBTM ≥ 36 /
BTM ≥ 31 relation-pruning attack (OPEN_PROBLEMS.md, OP-1, OP-2).

## Setting (dependencies)

* `G`: the group of **labeled** anchored cube states (the corner originally at
  (0,0,0) fixed in pose; corners, wings and the 24 centers all labeled). It acts
  on itself; a visible position is a coset `H·g`, where `H ≤ G` is the subgroup
  permuting center labels of equal color (Norskog's observation: visible
  positions are cosets, not group elements).
* A **syllable** is a pair `(i, ρ)` of an axis `i ∈ {x,y,z}` and a nonzero
  normalized residue `ρ = (0,c,b,a) ∈ (Z/4)^3` (PROOFS.md §2). It defines an
  element `g(i,ρ) ∈ G`. Its **weight** `c_M(ρ)` is the single-axis distance in
  metric M (OBTM or BTM), computed by BFS on the 64 residues.
* `W`: the set of finite syllable sequences with consecutive axes different
  (“alternating words”). `ev(w) ∈ G` is the product; the visible endpoint of `w`
  from solved is `H·ev(w)`; `wt(w)` is the sum of weights; `|w|` the number of
  syllables.
* **Coverage fact** (PROOFS.md §2, REPORTED BASELINE, re-derived in this
  branch's reading): if `d_M(s, x) ≤ D` then some `w ∈ W` has `wt(w) ≤ D` and
  `H·ev(w) = x`. It uses subadditivity `c_M(ρ+σ) ≤ c_M(ρ)+c_M(σ)` and that
  re-anchoring after any physical move gives the normalized syllable action.

## Order

Fix any total order on the `3·63 = 189` syllables. Define `u ≺ v` on `W` by
comparing `(wt, |·|)` lexicographically, then the syllable sequences
lexicographically.

**Lemma 1.** `≺` is a well-order on `W`, and for `x y z ∈ W`, `x y' z ∈ W`
with `y' ≺ y` we have `x y' z ≺ x y z`.

*Proof.* Every syllable has weight ≥ 1, so finitely many words have a given
weight; a total order with finite initial segments of each weight is a
well-order. Weight and length are additive. If `wt(y') < wt(y)` or
`|y'| < |y|` (equal weight) the claim follows from additivity. Otherwise
`|y'| = |y|`, so the two words agree on `x`, have equal length, and first
differ inside the `y` block, where `y'` is smaller. ∎

## Merging

**Lemma 2.** Let `v` be any finite syllable sequence (not necessarily
alternating). Repeatedly add adjacent syllables on the same axis and delete
zero residues. The result `m(v) ∈ W` satisfies `ev(m(v)) = ev(v)`,
`wt(m(v)) ≤ wt(v)`, and `|m(v)| < |v|` whenever `v ∉ W`.

*Proof.* Parallel layer turns commute, so the product of two same-axis
syllables is the syllable of the sum residue (the anchor exponent is already
normalized to 0). Subadditivity bounds the weight. Each merge strictly
reduces the number of syllables. ∎

## Reducible words and the theorem

Call `y ∈ W` **reducible** if there is `y' ∈ W` with `ev(y') = ev(y)` in `G`
and `y' ≺ y`. Call `y` **prefix-reducible** if there is `y' ∈ W` with
`H·ev(y') = H·ev(y)` (equality of visible positions only) and `y' ≺ y`.

**Theorem.** Let `R` be any set of reducible words and `P` any set of
prefix-reducible words. Let `W_{R,P}` be the set of `w ∈ W` having no factor
(contiguous sub-sequence) in `R` and no prefix in `P`. If `d_M(s,x) ≤ D`, then
some `w ∈ W_{R,P}` has `wt(w) ≤ D` and `H·ev(w) = x`. Consequently, for every
anchored corner configuration `u`,

  `#{x : corners(x) = u, d_M(s,x) ≤ D} ≤ #{w ∈ W_{R,P} : wt(w) ≤ D, corners(ev(w)) = u}`.

*Proof.* The set `S_x = {w ∈ W : H·ev(w) = x}` is nonempty and contains a word
of weight ≤ D (coverage fact). Let `w` be its `≺`-least element (Lemma 1);
then `wt(w) ≤ D` because `≺` compares weight first.

Suppose `w = p y q` with `y ∈ R`, witnessed by `y'`. The sequence `p y' q` has
the same `ev`. If it is alternating, Lemma 1 gives `p y' q ≺ w`. If not, the
only clashes are at the two boundaries; `m(p y' q) ∈ W` has the same `ev`,
weight `≤ wt(p y' q) ≤ wt(w)`, and if the weights are equal then
`wt(y') = wt(y)`, `|y'| ≤ |y|` and `|m(p y' q)| < |p y' q| ≤ |w|`. In every case
we obtain an element of `S_x` strictly below `w`: contradiction.

Suppose `w = y q` with `y ∈ P`, witnessed by `y'`. Then
`H·ev(y' q) = H·ev(y')·ev(q) = H·ev(y)·ev(q) = x`, and the same argument (one
boundary only) gives a smaller element of `S_x`: contradiction.

Hence `w ∈ W_{R,P}`. The corner map is a homomorphism `G → C` constant on
`H`-cosets, so the displayed inequality follows by sending each `x` to its
least word (an injection). ∎

## Remarks, failure conditions and verification requirements

1. **Group equality is essential for interior factors.** Visible equality
   `H·ev(y') = H·ev(y)` does *not* license replacement inside a word, because `H`
   is not normal in `G`. Only prefixes may use visible equality. An
   implementation that detects relations by comparing 96-facelet colorings
   (as `audit/shallow_audit.cpp` does) finds *visible* coincidences and must not
   use them as interior factors.
2. The theorem needs `R` only to consist of *genuinely reducible* words; it does
   not need `R` to be complete. A certificate therefore consists of, for each
   `y ∈ R`, an explicit `y'` and an exact equality check `ev(y') = ev(y)` on
   labeled states, plus `y' ≺ y`. This is independently checkable word by word.
3. Counting `W_{R,P}` with a corner endpoint is a transfer-matrix computation on
   (Aho–Corasick automaton state for `R ∪ P`) × (corner state). If the
   automaton is large, global counting (no corner conditioning) is the
   fallback; for OBTM it loses almost nothing (CLAUDE_EXP_001: corner fibers
   have min/avg = 0.9961 at budget 35).
4. The order on syllables is arbitrary but must be fixed once, and the same
   order must be used to decide reducibility and to build the automaton.
5. Not yet done: machine check of Lemma 2's commutation claim on the sticker
   model for all `3·63·63` same-axis pairs (the repository's Lean file
   `formal/Runs.lean` reportedly covers same-axis normalization; to be
   confirmed before reliance).
