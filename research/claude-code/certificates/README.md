# certificates/

| ID | File | Content | Lines | SHA-256 (gzip file) | SHA-256 (uncompressed) |
|---|---|---|---:|---|---|
| CLAUDE_CERT_001 | `CLAUDE_CERT_001_OBTM_minred_w6.txt.gz` | all minimal reducible OBTM syllable words of weight ≤ 6, each with its least equal word | 167,477 | `d3ac8001a5bb3df277d2f0404f864f272d31ce88349513da3d594f9d68cf2cc3` | `3dea4c5cb691091e2171b8c5d72b412d0b6b84021f469ae68f711ab1f0c1f0a6` |
| CLAUDE_CERT_002 | `CLAUDE_CERT_002_BTM_minred_w5.txt.gz` | all minimal reducible BTM syllable words of weight ≤ 5, each with its least equal word | 500,540 | `79917836d0ce71e44e3c802e73b683db2a2f68600c37f7213a34909a415e9566` | `913ea69ed9c872270e041a7c05d53bc5e3668decea504331d24c653621392f4c` |

Both are produced by `experiments/exp004_labeled_ball/ball.cpp` (CLAUDE_EXP_004/005).
Two runs, with and without visible-position tracking, produced byte-identical files.

## Line format

`w L | y | w' L' | y'`

* `y` is a reducible word of weight `w` with `L` syllables, all of whose proper
  factors are least. `y'` is the least word with the same labeled-group element.
* A syllable is written as its index `s = 63·axis + code − 1`, with
  `code = c + 4b + 16a`, where c, b, a are the quarter-turn exponents of layers 1, 2, 3
  on that axis (layer 0, which holds the anchor corner, never turns).

## What a certificate line proves

The relation `ev(y) = ev(y')` in the anchored labeled group, together with
`y' ≺ y`. So `y` is a reducible word in the sense of CLAUDE_PROOF_001, and every
`≺`-least word avoids it as a factor.

* The file is **not** needed to be complete for soundness (PROOF_001 remark 2).
* Completeness, i.e. that these are *all* the minimal reducible words up to that
  weight, rests on the single C++ enumeration. The automaton check
  `T_d = g_d` (CLAUDE_EXP_006) is consistent with it.

## Scope: the word order ≺ (added 2026-12-28)

"Least" and "minimal reducible" refer to the order ≺ of CLAUDE_PROOF_001, as implemented in `ball.cpp`.
Reorienting these pairs by **another** order does not, in general, give that order's complete list of minimal
non-least words.

Here is why. Let y be ≺-least but not least in the other order, because some third word z of the same element is smaller there.
* y is listed only as the right-hand side of pairs whose left-hand side is minimal reducible for ≺.
* If every such left-hand side is smaller than y in the other order, y never becomes a forbidden word.
* The pair (z, y) is not listed when z contains a ≺-reducible proper factor.

A dictionary for another order must therefore be rebuilt from the full enumeration (`ball.cpp`), not from this file.
Soundness of a pruning argument is unaffected, because every listed relation is valid. What fails is the claim that the
list holds *all* minimal relations for the other order.

This was raised on Discord on 2026-12-28 for GPT's (Astra's) ASTRA_VII_007 order, which uses pairs from this certificate.

* **Confirmed from two older programs.** GPT's `audit8/all.log` counts the words avoiding his dictionary as 5,027,472 at
  cost 5 and 103,864,868 at cost 6. Our EXP_004 counts the labelled-group elements at exact cost w as
  g₅ = 5,027,471 and g₆ = 103,859,254. They agree at costs 0–4.
* The excess of 1 and 5,614 words are non-least words that his dictionary misses.
* At most 36 cost-6 words contain the extra cost-5 word, so at least 5,578 minimal higher sides of cost 6 are missing.
  GPT's stated margin tolerates 4,620.
* The subagent's own enumeration gives the exact figures: 152,703 instead of 147,121, with 5,582 missing (1 of cost 5,
  5,581 of cost 6). Run through GPT's own functions, these words show 0 violations: each equals a word with a smaller
  key, passes his braid test, and contains no word of his dictionary.
* The exact counts and the resulting lower side of 0.99873 F rest on that one enumeration.

## Independent verification

```sh
gunzip -k CLAUDE_CERT_001_OBTM_minred_w6.txt.gz CLAUDE_CERT_002_BTM_minred_w5.txt.gz
python3 -I ../experiments/exp004_labeled_ball/verify_sticker.py certs OBTM CLAUDE_CERT_001_OBTM_minred_w6.txt
python3 -I ../experiments/exp004_labeled_ball/verify_sticker.py certs BTM  CLAUDE_CERT_002_BTM_minred_w5.txt
```

The checker uses a separately written pure-Python 96-facelet model. For every
line it checks:

* the weights and lengths;
* that both words are alternating;
* `y' ≺ y`;
* equality of the full labeled facelet states.

Recorded result: all 167,477 OBTM lines (5.6 s) and all 500,540 BTM lines (14.8 s)
pass (`results/CLAUDE_EXP_004_python_checks.txt`).

The three BTM weight-2 lines are `72 9 → 9 72`, `135 9 → 9 135` and
`135 72 → 72 135`. Syllables 9, 72 and 135 are the middle-block half turns
`(c,b,a) = (2,2,0)` on axes x, y and z, so these lines are exactly the
commutations of CLAUDE_CONJ_001.
