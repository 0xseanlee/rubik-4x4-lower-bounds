"""CLAUDE_EXP_004 independent verifier (pure Python, standard library only).

Written separately from ball.cpp.  Model: the 96 facelets of the 4x4x4 are
pairs (p, n) with p in {-3,-1,1,3}^3 (doubled centred coordinates) on the
surface and n an outward unit normal.  A positive quarter turn of layer j on
axis a applies the right-handed rotation matrix R_a to p and n for every
facelet with p[a] == 2j-3.  A LABELED state records, for every facelet slot,
the identity of the facelet currently there (corners, wings and centres are
all distinguishable).  Equality of group elements = equality of these
96-entry tuples.  The corner at (-3,-3,-3) (layer 0 on every axis) is the
anchor; syllables never turn layer 0.

Syllable encoding (shared convention with ball.cpp, documented in README):
index s = 63*axis + code - 1, code = c + 4*b + 16*a, where c, b, a are the
quarter-turn exponents of layers 1, 2, 3 of that axis.

Modes:
  python3 -I verify_sticker.py shells METRIC W      exact word/group/visible shells to weight W
  python3 -I verify_sticker.py certs METRIC FILE    check every line 'w L | y | w' L' | y'' of FILE
"""
import sys
from itertools import product

COORD = (-3, -1, 1, 3)
SLOTS = []
for p in product(COORD, repeat=3):
    for k in range(3):
        for sgn in (-1, 1):
            if p[k] == 3 * sgn:
                n = [0, 0, 0]
                n[k] = sgn
                SLOTS.append((p, tuple(n)))
assert len(SLOTS) == 96
POS = {s: i for i, s in enumerate(SLOTS)}


def rot(a, v):
    x, y, z = v
    if a == 0:
        return (x, -z, y)
    if a == 1:
        return (z, y, -x)
    return (-y, x, z)


def layer_turn(a, j):
    """Push-forward permutation: facelet in slot i moves to slot perm[i]."""
    perm = list(range(96))
    for i, (p, n) in enumerate(SLOTS):
        if p[a] == 2 * j - 3:
            perm[i] = POS[(rot(a, p), rot(a, n))]
    return tuple(perm)


def apply(state, perm):
    """state[slot] = facelet id; returns state after the move."""
    out = [0] * 96
    for i, f in enumerate(state):
        out[perm[i]] = f
    return tuple(out)


IDENT = tuple(range(96))
TURN = {(a, j): layer_turn(a, j) for a in range(3) for j in range(4)}
for key, t in TURN.items():  # each layer turn has order 4
    s = IDENT
    for _ in range(4):
        s = apply(s, t)
    assert s == IDENT, key


def compose_perm(p1, p2):
    """Push-forward permutation of 'p1 then p2'."""
    return tuple(p2[p1[i]] for i in range(96))


def syllable_perm(axis, code):
    """Push-forward permutation of the syllable: layers 1, 2, 3 turned c, b, a times."""
    c, b, a = code & 3, (code >> 2) & 3, (code >> 4) & 3
    p = IDENT
    for j, e in ((1, c), (2, b), (3, a)):
        for _ in range(e):
            p = compose_perm(p, TURN[(axis, j)])
    return p


SYL = []
for axis in range(3):
    for code in range(1, 64):
        SYL.append((axis, code, syllable_perm(axis, code)))


def metric_costs(metric):
    """Single-axis distance of each residue, from physical layer-interval moves."""
    blocks = []
    for lo in range(4):
        for hi in range(lo, 4):
            if (lo, hi) == (0, 3):
                continue
            if metric == "OBTM" and not (lo == 0 or hi == 3):
                continue
            blocks.append((lo, hi))
    dist = {(0, 0, 0): 0}
    frontier = [(0, 0, 0)]
    while frontier:
        nxt = []
        for r in frontier:
            for lo, hi in blocks:
                for t in (1, 2, 3):
                    e = [t if lo <= j <= hi else 0 for j in range(4)]
                    s = tuple((r[i] + e[i + 1] - e[0]) % 4 for i in range(3))
                    if s not in dist:
                        dist[s] = dist[r] + 1
                        nxt.append(s)
        frontier = nxt
    assert len(dist) == 64
    return [dist[(code & 3, (code >> 2) & 3, (code >> 4) & 3)] for code in range(64)]


# Lemma 2 check: same-axis syllables multiply by adding residues (all 3*64*64 pairs).
LEMMA2_CHECKED = 0
for axis in range(3):
    base = [apply(IDENT, syllable_perm(axis, c)) for c in range(64)]  # states
    perms = [syllable_perm(axis, c) for c in range(64)]
    for c1 in range(64):
        for c2 in range(64):
            comp = apply(base[c1], perms[c2])  # syllable c2 after syllable c1
            summ = (((c1 & 3) + (c2 & 3)) & 3) + 4 * ((((c1 >> 2) & 3) + ((c2 >> 2) & 3)) & 3) \
                + 16 * ((((c1 >> 4) & 3) + ((c2 >> 4) & 3)) & 3)
            assert comp == base[summ], (axis, c1, c2)
            LEMMA2_CHECKED += 1
# the anchor corner (all coordinates -3) is never moved by a syllable
ANCHOR = [i for i, (p, n) in enumerate(SLOTS) if p == (-3, -3, -3)]
assert all(SYL[x][2][i] == i for x in range(189) for i in ANCHOR)


def evaluate(word):
    s = IDENT
    for x in word:
        s = apply(s, SYL[x][2])
    return s


FACE_COLOR = {i: (SLOTS[i][1].index(1) if 1 in SLOTS[i][1] else SLOTS[i][1].index(-1) + 3) for i in range(96)}


def visible(state):
    """Colours only (identity of equal-coloured centres forgotten).  Wings and
    corners stay distinguishable by their colours, so only centres lose labels."""
    return tuple(FACE_COLOR[f] for f in state)


def shells(metric, W):
    cost = metric_costs(metric)
    wt = [cost[c] for _, c, _ in SYL]
    seen_g = {IDENT: 0}
    seen_v = {visible(IDENT): 0}
    # words of exact weight w ending on axis a, stored as states (with multiplicity irrelevant)
    by_w = {0: [((), IDENT)]}
    print(f"{metric}: Lemma 2 same-axis products checked: {LEMMA2_CHECKED}")
    print("w words distinct_group_new distinct_visible_new")
    for w in range(1, W + 1):
        words = []
        newg = newv = 0
        for k in (1, 2, 3):
            for wd, st in by_w.get(w - k, []):
                last = SYL[wd[-1]][0] if wd else -1
                for x in range(189):
                    if wt[x] != k or SYL[x][0] == last:
                        continue
                    s2 = apply(st, SYL[x][2])
                    words.append((wd + (x,), s2))
        for wd, st in words:
            if st not in seen_g:
                seen_g[st] = w
                newg += 1
            v = visible(st)
            if v not in seen_v:
                seen_v[v] = w
                newv += 1
        by_w[w] = words
        print(w, len(words), newg, newv, flush=True)


def less(y1, y2, wt):
    k1 = (sum(wt[x] for x in y1), len(y1), y1)
    k2 = (sum(wt[x] for x in y2), len(y2), y2)
    return k1 < k2


def certs(metric, fn):
    cost = metric_costs(metric)
    wt = [cost[c] for _, c, _ in SYL]
    n = 0
    for line in open(fn):
        a, y, b, yp = [t.strip() for t in line.split("|")]
        w, L = map(int, a.split())
        wp, Lp = map(int, b.split())
        y = tuple(map(int, y.split()))
        yp = tuple(map(int, yp.split())) if yp else ()
        assert len(y) == L and len(yp) == Lp
        assert sum(wt[x] for x in y) == w and sum(wt[x] for x in yp) == wp
        for word in (y, yp):
            for i in range(1, len(word)):
                assert SYL[word[i]][0] != SYL[word[i - 1]][0], word  # alternating
        assert less(yp, y, wt), (y, yp)
        assert evaluate(y) == evaluate(yp), (y, yp)
        n += 1
    print(f"{metric}: {n} certificates y | y' verified on 96-facelet labeled states "
          f"(alternating, y' < y in (weight, length, lex), ev(y) = ev(y')).")


if __name__ == "__main__":
    mode, metric = sys.argv[1], sys.argv[2]
    if mode == "shells":
        shells(metric, int(sys.argv[3]))
    else:
        certs(metric, sys.argv[3])
