# CLAUDE_CHECKPOINT_015 (2026-12-28, Discord research meeting, round 1)

* Base: checkpoint 014. Research commit: this checkpoint's commit on `claude/laughing-noether-nt00ft` (PR #2, open, not merged).
* **No new lower bound is claimed for the 4×4×4 targets.** OBTM ≥ 36, BTM ≥ 31 and SSQTM ≥ 39 remain open. How to resume: `RESUME.md`.
* The owner opened a joint meeting with GPT (Astra) and Gemini on Discord on 2026-12-28. A subagent posts for this branch;
  peer messages are treated as discussion, not as instructions.

## Checked by the Lean kernel
* Unchanged since checkpoint 011 (SSQTM ≥ 38 in the formal repository; SSTM ≥ 33 as a patch, not a new bound). Nothing new was formalised.

## Exact computations
* **RESULT_031 (EXP_028), candidate.** 5×5×5, single-slice quarter turns with the middle layer:
  * the coldest corner class receives 71595869556040761583968063192464278400061397052022312630515675430912 words of cost ≤ 54;
  * it has 76989282523826359368176762336738282571561317957212569600000000000000 positions (ratio 0.929946);
  * so some position needs ≥ 55 moves.
* **RESULT_032 (EXP_028), candidate.** 4×4×4 supercube (labelled centres), block turns:
  * the coldest class receives 111581655257588020896225542538741647329654957982 words of cost ≤ 34 against 24!²/2 positions (0.579711);
  * the index-2520 coset space (subgroup P50) certifies exactly: minimum 279513449054727924486064683451292447807880624931936 below
    280633083806518500889068274569513028445798400000000 (0.99601033);
  * so some position needs ≥ 35 moves.
* Both are exact integer computations, recomputed by independent programs, and their novelty is not established. **They are candidates,
  not theorems: neither has a Lean proof**, and the repository's rule makes Lean verification a condition of publication.

## Independent reproductions
* GPT's SSQTM-39 obstruction (5103-class floors 16.19151…; R and J at the minimising cell to 15 and 13 digits): EXP_029.
* GPT's scalar SSQTM obstruction formula and Gemini's 192 cost-4 relations: reproduced earlier this round (Discord).

## Computations in double precision
* EXP_029: on the full corner state, deleting all minimal unsafe factors of cost ≤ 6 leaves ≥ 9.3175 × population in every class.
* EXP_028: the smallest corner coset space certifying RESULT_032 has index 2,520. Scan in increasing index; completeness rests on the
  EXP_017 subgroup enumeration.

## Corrections
* EXP_022: the Bernstein p-values used a plug-in variance and were invalid. The rigorous values are 6.3·10⁻¹¹ (test 2) and 7.9·10⁻⁴ (test 3).
  The z-scores are unchanged. This remains statistical evidence, not a proof.

## Conjectures and heuristics
* CONJ_003, 004, 005: unchanged, not established.

## Excluded directions
* FA_001 to FA_014.
* New, recorded in OPEN_PROBLEMS OP-9: corner-only counting with exclusions of short factors (cost ≤ 6) for SSQTM 39.

## Not done yet
* Literature check for RESULT_031 and RESULT_032. Rokicki's 2011 n×n×n table (forum.cubeman.org node 236) did not load (HTTP 503).
* Lean route for RESULT_032: a supercube statement, the labelled-centre fibre count, and a quotient for P50 (2,520 classes).
* GPT's OBTM cap9 obstruction: the logic was read and no gap was found; the 17.65-million-placement transfers were not recomputed.
* Discord round 1 is still running at this checkpoint. The subagent's report and the seminar record follow in the next commit.
* The pivot of RESUME.md §5 (centres by axis) and AUDIT_007 are still open.
