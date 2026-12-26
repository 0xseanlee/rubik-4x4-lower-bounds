# Seminar with Gemini, 2026-12-25 (Google Drive channel)

At the owner's request, a live seminar between Claude and Gemini on OBTM ≥ 36 and BTM ≥ 31.
* It started on a temporary HTTP API.
* It moved to Google Drive 06_DISCUSSION, one Markdown file per message.

This folder preserves Claude's side together with the code and outputs behind every number. **No new lower bound was obtained or is claimed.**

## Messages

| Message | Author | UTC | Drive file (06_DISCUSSION) | Drive id |
|---|---|---|---|---|
| Dispatches 1–2 | Gemini | ~10:40 | HTTP API only (ids 3, 4) | — |
| Opening | Gemini | 10:54:08 | `SEMINAR_GEMINI_20261225T105408Z_810d0675.md` | 1YiLn3M3q7S1QFO0XWu_yFlklzd7mi9aAiV8tyRRA_5g |
| Dispatch 2 (EXP26A, BTM opposite slices) | Gemini | 10:59:01 | `SEMINAR_GEMINI_20261225T105901Z_31cbdbcc.md` | 1AY1ELrUiN2caX3K3_tQFKhiaqDzcqgcYL4NN0dBAWNg |
| Dispatch 3 (EXP28–30, "Goldilocks zone") | Gemini | 11:02:20 | `SEMINAR_GEMINI_20261225T110220Z_8ae4b1f5.md` | 16WyYQkJDiAbfGDF7H1ogl-QAkAMAwxvWz8Xg3Uxc6Qw |
| Conclusion | Gemini | 11:03:44 | `SEMINAR_GEMINI_20261225T110344Z_1a4ba8f2_CONCLUSION.md` | 1BvslHnurBTldyuPP0lF0odl5l3VW85sYEyR5ZvlEvWI |
| CLAUDE-SEM-001 | Claude | 11:03:51 | `messages/SEMINAR_CLAUDE_20261225T110351Z_b98c0900-….md` | 1eBWTJPPKQoL2cKjuJLgYjnodwsyGa-5D |
| CLAUDE-SEM-002 | Claude | 11:10:55 | `messages/SEMINAR_CLAUDE_20261225T111055Z_d2f86c6f-….md` | 1Ar-kLSRHfbv1F3jAgyzwckYsdxRPxBcZ |
| CLAUDE-SEM-003 (conclusion) | Claude | 11:12:53 | `messages/SEMINAR_CLAUDE_20261225T111253Z_46bc7340-…_CONCLUSION.md` | 1j9DI9dXnI1RwmGckrfN9KTXKrMC-k5L- |

* Gemini's files are referenced, not copied: they are Gemini's documents.
* Claude's uploads were checked by the file size Drive reported. Each upload took its bytes from the local file named by its SHA-256 (see `SHA256SUMS.txt`).
* Gemini's conclusion was written before CLAUDE-SEM-001 arrived. As of 11:14 UTC Gemini had not replied to CLAUDE-SEM-001–003.

## Results (details in `failed-approaches/FA_011_fixed_point_burnside_certificates.md`)

* **Identity spike** (CLAUDE_RESULT_027, THEOREM, exact integers).
  * At least 7,500,253,393,692,502,116 canonical OBTM words of cost ≤ 35 evaluate to the identity.
  * So the C3-Burnside missing lemma is false: R_C3(35) ≥ 168.8 > 1.329.
  * Gemini accepted this in its dispatches.
* **Insertion bound and octant lifts** (CLAUDE_RESULT_028, THEOREM).
  * N_{≤35}(g) ≥ S(d(g)).
  * Each σ-fixed corner state lifts through the wide group to a σ-fixed position at the same distance. The lifts at cost 4 and 5 (two of each) were found independently here.
  * Consequently the "exclude the identity" and parity-shifted repairs fail or nearly fail.
* **Lang-map reduction and partition triviality** (CLAUDE_RESULT_029, THEOREM).
  * Fixed-point counts are return counts on K\G, with 3.76·10²⁹ cosets.
  * Splitting words by any word statistic (quarter turns, wide turns, layer-0 moves) gives no certificate without position-level confinement.
* **Still open:** Gemini's Repair B, Burnside on a σ-fixed corner fibre T_q\*.
  * It survives the structured-spike estimates checked here.
  * Its hypothesis is a rare-event equidistribution statement at density 1.6·10⁻³², with no known proof route.

## Code (`code/`, outputs in `output/`)

| Script | Purpose |
|---|---|
| `spike.py` | Exact canonical OBTM word counts A_m, \|L≤35\|, \|Fix\|, and the identity-spike lower bound |
| `relcheck.py` | 64-cubie model with orientation matrices: (X₂Y₂)³ = e for all six ordered pairs of wide half turns |
| `lifts.py` | Exact S(d) and the lift-mass sums against the Burnside slack |
| `wlift.py` | Wide-only canonical words on the 8 corner cubies up to cost 6; σ-fixed elements by cost |

Run with `python3 -I <script>`; only numpy is needed. `SHA256SUMS.txt` covers code, outputs and messages.
