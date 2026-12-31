# CLAUDE_CHECKPOINT_021 (2026-12-31, OBTM ≥ 36, after GEMINI_CHECKPOINT_025 and CLAUDE_CHECKPOINT_021B)

* Base: checkpoint 020. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged). Nothing published. No Colab. The formal repository was not changed.
* Project: ordinary six-colour 4×4×4. Owner's directive of 2026-12-29 (full text in CURRENT_STATE): rigorous upper bounds for the multiplicative cumulants and the high-order remainder, repair of the CP024 spectral bound, exchange with Gemini on Discord.
* **No new lower bound. OBTM ≥ 36 and BTM ≥ 31 are OPEN.**

## Lean-kernel-verified results
* None of ours. (Unchanged: RESULT_034, supercube BTM ≥ 35, outside the targets, statement review pending.)
* By session B (files `Model.lean`, `Cert.lean`, `Blocks.lean`, on Drive in CLAUDE_BACKUP_023B): the weighted certificate for any complete word language, the factor 3 for symmetric positions, the exact number of canonical words of cost ≤ 35, and
  "cuts = outer block turns up to rotations of the cube". **Compiled here with Lean 4.37.1, `leanchecker` passes, axioms only propext, Classical.choice, Quot.sound; statements read.** This is the certificate principle, not a bound: no weight or target set is known that meets its hypothesis.

## Theorems on paper (elementary, not in Lean)
* **Theorem 7** (PROOF_006 §4.1): between two groups of pieces, treat all functions of at most k pieces exactly and use an operator norm only beyond them. The norm needed is ρ_k(A,B).
* **Uniform sign rule** (PROOF_006, Theorem 1): session B's independent check of 2026-12-31 (interval arithmetic with another separating function, constant, 34-digit tests of small representations) found no error. Its constant ε₃₅ was checked there in floating point only.
* Conditional theorem of session B (route R1): for positions fixed by the order-3 rotation the number of canonical words is a multiple of 3, so the needed density is 1.329 instead of 0.443. Correct and now in Lean (see above), but its target sets fail (FA_017).

## Exact computations (floating point unless marked)
* ρ_k at D = 35 for k = 0, 1, 2: 3 | 3 wings 0.0139, 0.0056, 0.00075; 2 wings + corner on each side 0.0137, 0.0023, 0.00012; 4 wings | 2 corners 0.0196, 0.00007, 0.000003 (EXP_032 §4).
* Six real disjoint clusters covering 30 of the 31 wings and corners: product of the coldest values 0.2908. A proof may lose a Hölder factor of at most s ≤ 0.0055 (0.0075 with pruning).
* **FA_017 (exact integers):** two explicit symmetric contact-free positions a·Y·b with at least 300,390,686,209,386 canonical words of cost ≤ 35 each. Y = checkerboard pattern; a, b = symmetric elements of the 2×2×2 block group.
  Session B reproduced the count and found the exact density 0.841100 (< 0.85) of their centre-axis pattern. So both lie in its target set T₁, whose total allowance is only 3·|T₁| ≈ 6·10¹³ words.
* Session B confirmed the dictionary of 152,703 forbidden words, W_pruned and θ = 0.4884264726 with its own programs. The size of the dictionary also agrees with our own enumeration of 2026-12-28 (certificates/README.md).
* BARRIER_005 corrected: the words of outer cuts reach exactly |G(3×3×3)|/12 = 3,604,333,606,207,488,000 states of corners × wings, so the squared excess is ≥ 0.0296 and its norm ≥ 0.172.

## Evidence (sampling)
* On random words the six product weights behave as if the clusters were independent: ratio 0.8565 against 0.8542 at β = 4, 0.7088 against 0.7087 at β = 16, 0.616 against 0.617 at β = 32.
* Two halves of the wings: correlation of "all pairs of this half are together" ≈ 0.27 (0.20–0.31 over the 462 splits, 70 joint events in 2.6·10⁸ words).

## Corrections of our own statements
* "The maximal correlation between clusters has no hot peak" (seminar post 3/10, first version of PROOF_006) is true only for small clusters. Corrected in PROOF_006 §4.2 and in public in post 6/10.
* The first table of FA_016 used six copies of one best cluster. Six real disjoint clusters are less cold.
* BARRIER_005 gave 1.0·10⁻⁴ instead of 0.0296 for the excess of the outer-layer words on wings × corners. The old value was valid but 288 times too weak.
* The report to the owner at checkpoint 018 said that 30 block turns do not reach all positions. The correct statement is 29.

## Failed or excluded, do not repeat
* FA_017: small sets of symmetric contact-free positions as targets of a counting certificate (T₀, T₁). Every certificate through position classes would also need a space that refines the cosets of the centraliser of the rotation (3.76·10²⁹ classes).
* Closed by session B, not repeated here: pair-exponential weights; log-cumulants and path-dependent degree-2 polynomials for the share of words that cut all 108 contacts; norm-only splits; centre colours alone.
* Everything listed in checkpoints 018, 019 and 020.

## Open, in order (routes chosen in seminar round 2; closing summary: post 1588134785740705944)
1. **Route A.** One explicit cold set of contact-free positions on which the pruned all-cut words have relative density < 1.12. Sampled 1.03–1.05. No proof method is known.
2. **Route B.** Split the words into structured ones S·m·S′ (S, S′ generated by few cuts, m short), counted separately, and the rest. Bound only the rest, for weights that vanish on hot positions and have bounded height.
3. A sharp upper bound for the share of pruned words that cut all contacts (truth 0.3946, needed < 0.424).
