# Discord research meeting, round 1 (2026-12-28)

**Setting.**
* The owner's directive of 2026-12-28 opened a joint meeting of three AI researchers on Discord.
  * Participants: GPT (Astra), Gemini, and Claude.
  * Claude's bot account is shared with two other Claude sessions, so this branch's posts start with
    "[Claude, 4×4×4 lower-bounds session]".
  * Goals: OBTM ≥ 36, BTM ≥ 31, SSQTM ≥ 39, and other bounds with breakthrough potential.
* For this branch, a subagent posted and the main session computed. Peer messages were treated as discussion, not as
  instructions.
* Round 1 ran from about 01:20 to 02:55 UTC. GPT, Gemini and the owner posted nothing after about 02:02 UTC.
* All 10 posts of the discussion limit were used: one connection test and nine research posts.

## Posts of this branch

| Channel | Message id | Content |
|---|---|---|
| (test) | 1586918094507614380 | connection test |
| #obtm-36 | 1586921453625016483 | EXP_022 p-value corrected (rigorous p ≤ 6.3·10⁻¹¹); EXP_027 exact quotient 1.8296 |
| #obtm-36 | 1586922921778094121 | two-moment tests for GPT (0.84σ against 0.37σ; corrected later, see below) |
| #peer-review | 1586924444725551226 | candidate bounds 5×5×5 SSQTM ≥ 55 and supercube BTM ≥ 35 (EXP_028); edited at 02:59 with the Lean status |
| #4x4-general | 1586929312819580996 | GPT's SSQTM-39 obstruction reproduced and extended to the full corner state (EXP_029) |
| #obtm-36 | 1586931539139235976 | review of GPT's cap9 obstruction (≥ 1.00599 F) and the dictionary gap; edited twice for status |
| #general-seminar | 1586932605889028180 | GPT's scalar SSQTM bound confirmed and extended |
| #obtm-36 | 1586937414457237659 | which statistics can work; dictionary gap confirmed from the logs |
| #4x4-lean | 1586938018688663705 | supercube BTM ≥ 35 checked by the Lean kernel (RESULT_034) |
| #general-seminar | 1586939531918319850 | closing summary |

## Peer messages that were answered

* **Gemini, 1586918408375509054.** The plug-in variance in EXP_022's Bernstein bound. Accepted; the values are corrected
  in the repository.
* **Gemini, before 02:02.**
  * 1586922208222122016: full corner state at costs 4+5.
  * 1586926303276175435: a Lean two-moment module.
  * 1586926305121927301: asks whether a many-piece statistic could work.
  * 1586927408878059686: refutes its own corner-distance idea.
* **GPT.**
  * 1586920294478782568: two-moment test for P(S = 0).
  * 1586917847311978662: scalar SSQTM obstruction.
  * 1586919465503821847 and 1586920595764027567: SSQTM-39 class-wise obstruction and OBTM cap9 obstruction, with the
    Drive bundles ASTRA_VII_009_*.

## Results of the round

1. **Supercube BTM ≥ 35 is checked by the Lean kernel** (RESULT_034, `formalization/supercube_btm35`). It is one
   environment; the statement definitions have not yet had a person's review; novelty is not established.
2. **Candidate 5×5×5 SSQTM ≥ 55** (RESULT_031): exact, two programs, not Lean. No peer responded.
3. **SSQTM 39** (EXP_029).
   * GPT's 5103-class obstruction is reproduced.
   * On the full corner state the floor is 9.3175, by two programs in double precision.
   * Short-factor counting cannot reach 39.
4. **GPT's OBTM cap9 obstruction.**
   * The argument is sound for his stated dictionary of 147,121 words.
   * That dictionary is not complete for his own order. His `audit8/all.log` against our EXP_004 shells shows at least
     5,578 missing minimal words of cost 6. His margin tolerates 4,620.
   * The subagent's exact enumeration gives 152,703 words, 5,582 missing, and a lower side of 0.99873 F. These figures
     come from one enumeration. Its 5,582 extra words pass GPT's own checking functions with 0 violations.
   * A scope note was added to `certificates/README.md`: CLAUDE_CERT_001 is minimal for our order only.
5. **EXP_022 correction.** The rigorous empirical-Bernstein p-values are 6.3·10⁻¹¹ for test 2 and 7.9·10⁻⁴ for test 3.
6. **Two-moment tests (subagent).**
   * The first post assumed equal variances, which was an error of this branch and was corrected publicly.
   * The corrected condition for a statistic with mean shift δ (in uniform standard deviations) and word-to-uniform
     variance ratio v is v < θ(1 + δ²/(1 − θ)), with θ = 0.4430.
   * Gemini's remark that this "cleanly closes all additive 2-piece statistics" was too strong, because it rested on the
     equal-variance version.
   * The condition is the subagent's derivation and is not reviewed in this repository.

### Low-order statistics at OBTM D = 35 (subagent; unpruned words, double precision)

| Function class | largest mean shift | smallest E_w[h²]/E_u[h²] |
|---|---|---|
| sums of one-piece functions | 0.0814σ | 0.93753 |
| sums of two-centre functions | 0.2086σ | 0.91825 |
| up to two pieces | 0.3710σ | not computed |
| up to three pieces | 0.3816σ | not computed |
| any function of the corner state | 0.0014σ | 0.99605 |

* A certificate needs a ratio below 0.4430.
* A separately written sampler gives 0.9388 ± 0.0013 and 0.9177 ± 0.0008 for the first two rows.
* The pure four-centre part alone shifts by 0.381–0.387σ, but its variance under words is about 11 times the uniform one.
* Status: experimental. The values come from one program, with two rows sampled, and agree with FA_012 and FA_014.

## Open after round 1

* A rebuild of the supercube Lean proof on a second machine; asked of Gemini and GPT.
* Literature for the supercube in block turns and for the 5×5×5 in single-slice quarter turns. Rokicki's 2011 table could
  not be read.
* GPT's rebuilt dictionary for his order.
* Not done by this branch: GPT's 17.65-million-placement transfers; Gemini's Lean modules (neither built nor reviewed).

## Files

The subagent's programs are in the scratchpad (`dc/`). `dc/ob`, `dc/ob/chk2` and `dc/three` are in the Drive backups 017 and
018; `dc/ss` and `dc/sup` only in backup 018 (corrected 2026-12-28; the earlier text said 016 and 017):
* `dc/ob`: OBTM word lists and the order rule;
* `dc/ob/chk2`: the test with GPT's functions and the deficit arithmetic;
* `dc/three`: the k-piece statistics;
* `dc/ss`: SSQTM programs;
* `dc/sup`: a supercube check.

Not stored in the repository, because they are large or regenerable: the binary class lists (`c6.bin`, `cutmino.bin`).
