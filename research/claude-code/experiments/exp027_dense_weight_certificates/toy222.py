"""Weighted counting certificates on the 2x2x2 cube (HTM, one corner fixed): 3,674,160 states, diameter 11 (known).

1. BFS distances, exact number r_D(x) of canonical words of length <= D for every state x.
2. Contact count n(x) (12 adjacent cubie pairs of the solved cube that are still adjacent in the same way), and the
   weights C(a - n, 2) and C(a - n, 2) C(b - n, 2) : sums over words from the full table and from a few-body recursion.
3. Coverage check of the weighted principle: Sum_w g(w) >= Sum_x g(x) for D = 11 and every g tried, and the smallest
   ratio over ALL functions of n (what a certificate built from n alone can reach) for D = 9 and 10.
"""
import sys, os, time, itertools
import numpy as np
from math import comb
t0 = time.time()
P = list(itertools.product((0, 1), repeat=3)); 
def rot(a, p):
    b, c = (a + 1) % 3, (a + 2) % 3; q = list(p); q[b] = 1 - p[c]; q[c] = p[b]; return tuple(q)
def drot(a, d):
    ax, s = d; b, c = (a + 1) % 3, (a + 2) % 3
    return d if ax == a else (c, s) if ax == b else (b, -s)
ST = [(p, ax) for p in P for ax in range(3)]; I = {s: i for i, s in enumerate(ST)}
def stperm(a):      # quarter turn of the layer with coordinate 1 on axis a; cubie (0,0,0) never moves
    m = np.arange(24)
    for (p, ax) in ST:
        if p[a] == 1: m[I[(p, ax)]] = I[(rot(a, p), drot(a, (ax, 1 if p[ax] else -1))[0])]
    return m
moves = []
for a in range(3):
    q = stperm(a); x = np.arange(24)
    for k in range(3): x = q[x]; moves.append((a, x.copy()))
# full state space: positions of the axis-0 sticker of cubies 1..7
start = np.array([3 * i for i in range(1, 8)], dtype=np.int64); pw = 24 ** np.arange(7, dtype=np.int64)
layers = [np.array([start @ pw])]; seen = layers[0]
def dec(c): return np.stack([(c // pw[i]) % 24 for i in range(7)], 1)
while True:
    S = dec(layers[-1]); new = np.unique(np.concatenate([m[S] @ pw for _, m in moves])); new = new[~np.isin(new, np.concatenate(layers[-2:]), assume_unique=False)]
    if len(new) == 0: break
    layers.append(new)
print('sphere sizes', [len(l) for l in layers], 'total', sum(map(len, layers)), '%.1fs' % (time.time() - t0), flush=True)
code = np.concatenate(layers); dist = np.concatenate([np.full(len(l), i, dtype=np.int8) for i, l in enumerate(layers)])
o = np.argsort(code); code = code[o]; dist = dist[o]; N = len(code); S = dec(code)
nbr = [np.searchsorted(code, m[S] @ pw).astype(np.int32) for _, m in moves]
s0 = int(np.searchsorted(code, start @ pw))
# word counts by last axis: words of length j that end in state x
G = np.zeros((3, N), dtype=np.int64); tot = np.zeros(N, dtype=np.int64); tot[s0] = 1; r = {}
E = np.zeros(N, dtype=np.int64); E[s0] = 1
for j in range(1, 12):
    H = np.zeros((3, N), dtype=np.int64)
    for i, (a, _) in enumerate(moves):
        src = E if j == 1 else G[(a + 1) % 3] + G[(a + 2) % 3]
        H[a][nbr[i]] += src            # nbr[i] is a permutation of the states
    G = H; tot += G.sum(0); r[j] = tot.copy()
words = lambda D: 1 + 9 * (6 ** D - 1) // 5
for D in (9, 10, 11): assert r[D].sum() == words(D); print('D', D, 'words', words(D), 'words/N %.4f' % (words(D) / N), 'uncovered', int((r[D] == 0).sum()))
# contacts: adjacent cubies (0..7), same relative placement as in the solved cube up to a rotation of the whole cube
full = np.concatenate([np.zeros((N, 1), dtype=np.int64), S], 1)
gens = []
def rotall(a):
    m = np.empty(24, dtype=np.int64)
    for (p, ax) in ST: m[I[(p, ax)]] = I[(rot(a, p), drot(a, (ax, 1 if p[ax] else -1))[0])]
    return m
R = [np.arange(24)]
for g in R:
    for a in range(3):
        h = rotall(a)[g]
        if not any((h == x).all() for x in R): R.append(h)
assert len(R) == 24
edges = [(i, j) for i in range(8) for j in range(i + 1, 8) if sum(x != y for x, y in zip(P[i], P[j])) == 1]
good = {}
for (i, j) in edges:
    T = np.zeros((24, 24), dtype=bool)
    for g in R: T[g[3 * i], g[3 * j]] = True
    good[i, j] = T
n = sum(good[e][full[:, e[0]], full[:, e[1]]].astype(np.int64) for e in edges)
print('contact histogram', np.bincount(n, minlength=13).tolist())
# few-body recursion for sums over words of C(n, k): one run per k-subset of contacts, state = places of the cubies involved
def few_body(sub, D):
    cub = sorted({c for e in sub for c in e}); m = len(cub); shape = (24,) * m
    phi = np.ones(shape, dtype=np.int64)
    for e in sub:
        ax = [cub.index(e[0]), cub.index(e[1])]; T = good[e].astype(np.int64)
        phi = phi * T.reshape([24 if i in ax else 1 for i in range(m)])
    act = lambda v, p: v[np.ix_(*([p] * m))]        # value after the move p
    F = [phi] * 3; total = phi.copy()               # F[b]: sums over words of length j whose first axis is not b
    for j in range(1, D + 1):
        V = [sum(act(F[a], q) for aa, q in moves if aa == a) for a in range(3)]
        total = total + V[0] + V[1] + V[2]; F = [V[1] + V[2], V[0] + V[2], V[0] + V[1]]
    return int(total[tuple(3 * c for c in cub)])
D = 9; mom = {}
for k in (1, 2, 3):
    if k == 3 and '--k3' not in sys.argv: break
    t = time.time(); v = sum(few_body(sub, D) for sub in itertools.combinations(edges, k)); w = sum(int(c) * comb(i, k) for i, c in enumerate(np.bincount(n, weights=r[D], minlength=13)))
    mom[k] = v; print('k=%d  sum over words of C(n,k): few-body %d, full table %d, equal %s  %.1fs' % (k, v, w, v == w, time.time() - t), flush=True); assert v == w
def report(name, g):
    out = []
    for D in (9, 10, 11):
        L = int((r[D] * g).sum()); U = int(g.sum()); out.append('D=%d: %d vs %d = %.4f%s' % (D, L, U, L / U, '  PROVES diameter > %d' % D if L < U else ''))
        if D == 11: assert L >= U
    print(name, '|', ' | '.join(out))
report('g = 1', np.ones(N, dtype=np.int64))
for a in range(2, 14): report('C(%d-n,2)' % a, (a - n) * (a - 1 - n) // 2)
best = {}
for D in (9, 10):
    h = np.bincount(n, weights=r[D], minlength=13) / np.maximum(np.bincount(n, minlength=13), 1); print('D', D, 'mean number of words per state by n:', [round(x, 3) for x in h if x > 0])
np.savez_compressed(os.environ.get('OUT222', '/tmp/t222.npz'), code=code, dist=dist, r9=r[9], r10=r[10], n=n.astype(np.int8))
print('time %.1fs' % (time.time() - t0))
