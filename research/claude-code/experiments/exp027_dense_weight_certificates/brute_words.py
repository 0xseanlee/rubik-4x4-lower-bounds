"""Brute force check of kdp.cpp: enumerate every canonical word of cost <= D (small D), build the full state, count contacts."""
import numpy as np, itertools, sys
from collections import Counter
from model import *
D = int(sys.argv[1]) if len(sys.argv) > 1 else 3
pmW, pmC, pmK = perms('W'), perms('C'), perms('K')
def rotl(pm, a, ls, k):
    P = np.arange(24)
    for l in ls: P = pw(pm[a, l], k)[P]
    return P
tw = {(a, i, k): tuple(rotl(pm, a, range(i + 1, 4), k) for pm in (pmW, pmC, pmK)) for a in range(3) for i in range(3) for k in (1, 2, 3)}
syl = {a: [] for a in range(3)}
for a in range(3):
    for d in itertools.product(range(4), repeat=3):
        if d == (0, 0, 0): continue
        P = [np.arange(24)] * 3
        for i in range(3):
            if d[i]: P = [tw[a, i, d[i]][z][P[z]] for z in range(3)]
        syl[a].append((sum(x > 0 for x in d), tuple(P)))
adj = lambda p, q: sum(abs(x - y) for x, y in zip(p, q)) == 1
CW = []
for i, p in enumerate(W):
    d = [a for a in range(3) if p[a] in (1, 2)][0]; q = list(p); q[d] = 0 if p[d] == 1 else 3; q = tuple(q)
    CW.append((i, iK[(q, (d, 1 if q[d] == 3 else -1))]))
DD = [(i, j) for i in range(24) for j in range(i + 1, 24) if adj(W[i], W[j])]
CC = [(i, j) for i in range(24) for j in range(i + 1, 24) if adj(C[i], C[j])]
WC = [(i, j) for i in range(24) for j in range(24) if adj(W[i], C[j])]
face = np.array([[2 * i + (p[i] == 3) for i in range(3) if p[i] in (0, 3)][0] for p in C])
# chirality of a wing-centre contact: sign of det(edge direction, face normal, direction from wing to centre)
def chir(i, j):
    p, q = np.array(W[i]), np.array(C[j]); e = [a for a in range(3) if W[i][a] in (1, 2)][0]
    n = [a for a in range(3) if C[j][a] in (0, 3)][0]
    E = np.zeros(3); E[e] = 1 if p[e] == 1 else -1; N_ = np.zeros(3); N_[n] = 1 if q[n] == 3 else -1
    return round(np.linalg.det(np.array([E, N_, q - p])))
WC1 = [c for c in WC if chir(*c) == 1]; WC2 = [c for c in WC if chir(*c) == -1]
assert len(WC1) == len(WC2) == 24
def counts(w, c, k):   # w[slot] = wing piece in the slot, etc.
    # corner sticker/wing contact: same (wing, sticker) pair as at the start
    n1 = sum((w[i], k[j]) in CWs for i, j in CW); n2 = sum(tuple(sorted((w[i], w[j]))) in DDs for i, j in DD)
    n3 = sum(face[c[i]] == face[c[j]] for i, j in CC)
    n4 = sum(face[c[j]] == WF[0][w[i]] for i, j in WC1); n5 = sum(face[c[j]] == WF[1][w[i]] for i, j in WC2)
    return n1, n2, n3, n4, n5
CWs, DDs = set(CW), set(DD); WF = ({i: face[j] for i, j in WC1}, {i: face[j] for i, j in WC2})
cnt = Counter()
def rec(st, cost, last):
    cnt[counts(*st)] += 1
    for a in range(3):
        if a == last: continue
        for c, P in syl[a]:
            if cost + c <= D:
                # piece in slot s goes to slot P[s]
                n = []
                for z in range(3): v = np.empty(24, dtype=int); v[P[z]] = st[z]; n.append(v)
                rec(tuple(n), cost + c, a)
rec((np.arange(24),) * 3, 0, -1)
tot = sum(cnt.values()); print('words', tot)
ff = lambda n, k: int(np.prod([n - i for i in range(k)])) if k else 1
for k in [k for k in itertools.product(range(4), repeat=5) if 0 < sum(k) <= (3 if D <= 2 else 2)]:
    print(k, sum(m * np.prod([ff(n[i], k[i]) for i in range(5)]) for n, m in cnt.items()))
