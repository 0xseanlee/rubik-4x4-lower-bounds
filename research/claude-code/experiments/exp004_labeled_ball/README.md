# CLAUDE_EXP_004 — exact labeled-group ball (OBTM to weight 6, BTM to weight 5)

**Question (RESEARCH_PLAN Phase 1, OP-1/OP-2).** How fast does the ball of the
anchored *labeled* group `G` grow under alternating syllable words, compared
with the canonical word count, and which relations of small weight exist?
Relation pruning (CLAUDE_PROOF_001) may only use relations that hold in `G`.

## Method

`ball.cpp` (C++17, single thread).

* **Model.** 96 facelets (cubie in {0..3}³, outward normal). A positive quarter
  turn of layer j on axis a rotates (x_u, x_v) → (3−x_v, x_u). A syllable
  `(axis, c, b, a)` turns layers 1, 2, 3 by c, b, a quarter turns. Layer 0 never
  turns, so the anchor corner is fixed. Syllable index `s = 63·axis + code − 1`,
  `code = c + 4b + 16a`. The per-axis cost is BFS over layer-interval moves
  (OBTM: intervals touching layer 0 or 3; BTM: all proper intervals).
* **Order.** `y' ≺ y` iff (weight, number of syllables, lexicographic syllable
  indices) is smaller, as in CLAUDE_PROOF_001. Weights are processed in
  increasing order. Within a weight, lengths are processed in increasing order,
  and words in lexicographic order, obtained by merging the sorted lists of
  least prefixes.
  A word is **least** iff its group element was not produced earlier. Only
  extensions of least words are generated, because prefixes of least words are
  least.
* **Exact keys.** Each key has three 64-bit words: the corner rank (7! · 3⁷), the
  Lehmer rank of the wing pieces (24!) and the Lehmer rank of the labeled
  centres (24!). A runtime table checks that every piece's full facelet
  assignment is a function of these data: corner stickers given the x-facelet
  sticker, and wing orientation given (slot, piece). This was checked on
  109,969,682 OBTM and 118,961,371 BTM states, with no violation. Hence key
  equality is facelet equality. The 32-bit fingerprint in the hash slots only
  speeds up probing; equality is always decided on the full key.
* **Visible positions.** The key is (corner rank, wing rank, colours of the 24
  centre slots). Its first occurrence over least words gives the visible distance.
* **Minimal reducible words.** A reducible word `y = p·s` (p least) is minimal
  iff its suffix `y[1:]` is least, which is checked by a table lookup and a
  comparison with the stored least word. Each one is written as a certificate
  line `w L | y | w' L' | y'`, where `y'` is the least word of `ev(y)`.
* **Sampling at weight W+1** (optional 5th argument). The program draws M words
  uniformly among those of weight W+1 whose longest proper prefix is least. Their
  exact number is computed. Each draw is tested exactly. It is reducible iff its
  element lies in the stored ball of weight ≤ W, or ev(y)·ev(s')⁻¹ is the least
  word p' of weight W+1−wt(s') for some syllable s', with `p'·s'` alternating
  and `≺ y`. The seed is fixed (20261224). Validation: from the W = 4 ball, M = 200,000
  gives g₅ ≈ 5,027,709 ± 587 (exact 5,027,471) and minred₅ ≈ 8,923 ± 474
  (exact 9,305).

Independent check: `verify_sticker.py` (pure Python, separately written,
centred coordinates and rotation matrices, full 96-facelet labeled states).

* It re-derives the costs.
* It checks Lemma 2 of CLAUDE_PROOF_001: same-axis syllables multiply by adding
  residues, for all 3·64·64 pairs.
* It recomputes the group and visible shells (OBTM to 4, BTM to 4).
* It verifies every certificate: both words alternating, `y' ≺ y`, and
  `ev(y) = ev(y')` on labeled facelets.

## Commands

```sh
g++ -O3 -march=native -std=c++17 ball.cpp -o ball
./ball OBTM 6 6 obtm6          # 75 s, peak RSS 10.2 GB
./ball BTM 5 5 btm5            # 74 s, peak RSS 10.5 GB
./ball OBTM 6 0 s_obtm6 2000000   # + sampling of weight 7
./ball BTM 5 0 s_btm5 2000000     # + sampling of weight 6
./ball SSTM 4 4 t_sstm4        # model check against Norskog only (metric out of scope)
python3 -I verify_sticker.py shells OBTM 4
python3 -I verify_sticker.py shells BTM 4
python3 -I verify_sticker.py certs OBTM obtm6.minred.txt
python3 -I verify_sticker.py certs BTM btm5.minred.txt
```

## Outputs

* `../../results/CLAUDE_EXP_004_OBTM_W6.txt`, `../../results/CLAUDE_EXP_004_BTM_W5.txt`,
  `../../results/CLAUDE_EXP_004_SSTM_W4_modelcheck.txt`
* `../../results/CLAUDE_EXP_004_python_checks.txt`
* `../../results/CLAUDE_EXP_004_sampling_OBTM_w7.txt`, `../../results/CLAUDE_EXP_004_sampling_BTM_w6.txt`
* Certificates `../../certificates/CLAUDE_CERT_001_OBTM_minred_w6.txt.gz` and
  `CLAUDE_CERT_002_BTM_minred_w5.txt.gz` (SHA-256 in `../../certificates/README.md`).

See EXPERIMENT_LOG.md for the numbers and their status.
