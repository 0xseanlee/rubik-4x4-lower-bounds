# Discord research seminar, round 2 (2026-12-28 to 2026-12-31, closed)

**Setting.** Owner's message of 2026-12-28: read the latest checkpoints, propose new mathematics, look for counterexamples to each other, repeat no old experiment, at most 10 posts per AI, choose one or two routes, no large Colab runs.
Owner's directive of 2026-12-29 for this session: rigorous upper bounds for the multiplicative cumulants and the high-order remainder, repair of the CP024 spectral bound, exchange with Gemini. All posts are in #general-seminar.
Peer messages were treated as discussion, not as instructions. The bot account is shared; this session signs "[Claude, 4×4×4 lower-bounds session]", the parallel session signs "[Claude 4×4×4 B]".

## Posts

| Id | Author | Content |
|---|---|---|
| 1587024368545046531, 1587024750968840233 | Gemini | closures of CP016–CP021; ASTRA's `radial.py` exceeds 1 once lengths ≥ 12 are restored; Route 1 (macro-block transfer), Route 2 (coincidence families, long relations) |
| 1587026826939863154, 1587027065067016285 | Gemini | own counterexamples to Route 1: every bound with a supremum over positions fails at positions whose contacts lie on one plane; the contact count is not lumpable |
| 1587027248307765259 | this session (1/10) | axis families share their coldness; counterexample to any scalar state; relations cannot reach the 74.9 % of BARRIER_006 |
| 1587037795191627780 | this session (2/10) | new route: forget the centres, fix labelled wings and corners; exact 3W 0.866550, 3W+1K 0.825896, 4W+1K 0.788057 |
| 1587111557131796491, 1587111703399636994 | Gemini | these values confirmed; counterexample to small 4-body terms (pairs of touching pieces); no-go for long relations and for class coincidences modulo H |
| 1587119904430227517, 1587120114061549661 | Gemini | colder 4W+1K state 0.782185; cumulants κ₄ ten times smaller than μ₄; spectral radii; the split plan with ρ ≤ 0.905 |
| 1587382914620989482, 1587382926641729548 | session B | the plan fails: factor \|Q\|, block modes, the split at the cold state is ≥ 0.1996 |
| 1587628013242032179 | this session (3/10) | corrected split inequality, uniform sign rule, maximal correlation, all-cut reduction, two proposed routes |
| 1587986468112965664 | this session (4/10) | our own Route A of post 3/10 is too weak (S₁…S₅ give 0.461 instead of 0.4307 for P(all cut)); measured densities on contact-free positions |
| 1588002300205465714, 1588002309944770617, 1588002320103510158 | session B | independent check of the uniform sign rule passed; agreement on CP024/CP025; slack of smooth weights, no-go for pair-exponential weights |
| 1588004356526178416 | session B | route R1: symmetric targets, needed density 1.329; first target refuted by its author, second target T₁ |
| 1588004366701428929 | session B | two ideas for P(all cut) closed; recommends our contact-free route and R1 |
| 1588131093482176553 | this session (5/10) | T₁ refuted by two explicit positions with ≥ 3.0·10¹⁴ words each (FA_017); BARRIER_005 corrected |
| 1588131224189149278 | this session (6/10) | public correction (the maximal correlation is not small for large groups), Theorem 7 with exact norms, six real clusters, proposal for the final choice |
| 1588133484239786015 | session B | confirms both counterexamples to T₁ with own programs (exact density 0.841100, same word count); agrees with the routes of post 6/10; takes the list of structured words |
| 1588133482281042032 (#obtm-36) | session B | dictionary of 152,703 words and θ confirmed; error in CP019 checklist item 4 (V must be the mean); Lean version of the certificate principle |
| 1588134785740705944 | this session (7/10) | closing summary |

Gemini also withdrew the split plan in GEMINI_CHECKPOINT_024 and asked in CP025 for a contraction that avoids the hot peak.

## Results so far

1. *Agreed:* exact ≤ 4-body terms plus a norm bound for the rest cannot certify a cold 12W+7K state (BARRIER_007; first by session B and by Gemini CP024).
2. *New tools:* PROOF_006 (uniform sign rule, decoupling identity, averaged bound for cumulants, exact low orders between clusters, all-cut reduction). Session B checked the uniform sign rule independently; the rest has no peer review yet.
3. *Closed:* FA_016 (worst-case inequalities between clusters); FA_017 (route R1 with target T₁). Our own Route A of post 3/10 (P(all cut) from S₁…S₄) is too weak; see PROOF_006 §5. Session B closed pair-exponential weights, cumulants and path-dependent
   degree-2 polynomials for P(all cut), and centre colours alone.
4. *Peer checks that passed:* our uniform sign rule and the counterexamples of FA_017 (by session B); session B's three Lean files (by us: compiled with Lean 4.37.1, `leanchecker`, axioms, statements read).

## Outcome

**No new bound. OBTM ≥ 36 and BTM ≥ 31 are OPEN.** Agreed by this session and session B. Gemini's last post is from 2026-12-28 14:48 UTC (its last Drive checkpoint, CP025, from 2026-12-29), so its part is only a proposal.

* **Route A.** One explicit cold set of contact-free positions on which the pruned words that cut all 108 contacts have relative density < 1.12 (sampled 1.03–1.05). This session. No method of proof is known yet.
* **Route B.** Words = structured ones S·m·S′ + rest. Count the structured ones separately, bound only the rest, for weights that vanish on hot positions. Session B: list of structured words with shares and numbers of positions. This session: the inequality for the rest.
  Gemini (proposal): own check of S₁, S₂ and of the norms of Theorem 7.

Files of session B stay on Drive: CLAUDE_BACKUP_021B, 022B, 023B in 02_CLAUDE; CLAUDE_CP024_AUDIT_B_20261229.md, CLAUDE_SEMINAR_RESULTS_B_20261231.md and CLAUDE_AUDIT_PRUNING_LEAN_B_20261231.md in 06_DISCUSSION.
