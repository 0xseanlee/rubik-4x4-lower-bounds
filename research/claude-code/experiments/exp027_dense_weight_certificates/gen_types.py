"""Write the pair-configuration tables used by kdp.cpp.

A "pair type" is an unordered or ordered pair of pieces whose adjacency on the cube is a contact.
  cw   corner sticker + the wing next to it along the sticker's edge      576 configurations
  dd   the two wings of one edge (unordered)                              276
  cc   two centres, unordered, counted when they have the same colour     276
  wc1, wc2   wing sticker + centre next to it on the same face            576 each (two chiral types)
For every type: the action of the 9 interface twists of the z axis, of the 8 rotations that keep the z axis
(as a line), of two rotations rx, ry that carry the x axis and the y axis to the z axis, and the start and
final sets (as 0/1 flags).
"""
import numpy as np, sys
from model import *
out = sys.argv[1] if len(sys.argv) > 1 else 'types.bin'
pmW, pmC, pmK = perms('W'), perms('C'), perms('K')
def comp(p, q):            # first p then q
    return q[p]
def layers(pm, a, ls, k):  # rotate the layers in ls about axis a by k quarter turns
    P = np.arange(24)
    for l in ls: P = comp(P, pw(pm[a, l], k))
    return P
def rot3(a, k): return tuple(layers(pm, a, range(4), k) for pm in (pmW, pmC, pmK))
# rotation group by closure, with the induced action on signed axes
gens = [rot3(a, 1) for a in range(3)]
key = lambda g: tuple(g[0]) + tuple(g[1])
G = [tuple(np.arange(24) for _ in range(3))]; seen = {key(G[0])}
for g in G:
    for h in gens:
        n = tuple(comp(g[i], h[i]) for i in range(3))
        if key(n) not in seen: seen.add(key(n)); G.append(n)
assert len(G) == 24
def axis_image(g, a):      # image of the axis a (as a line) under g: follow the centre block of face (a, 3)
    c = [i for i, p in enumerate(C) if p[a] == 3][0]
    q = C[g[1][c]]
    return [i for i in range(3) if q[i] in (0, 3)][0]
stab = [g for g in G if axis_image(g, 2) == 2]; assert len(stab) == 8
rx = [g for g in G if axis_image(g, 0) == 2][0]; ry = [g for g in G if axis_image(g, 1) == 2][0]
tw = [tuple(layers(pm, 2, range(i + 1, 4), k) for pm in (pmW, pmC, pmK)) for i in range(3) for k in (1, 2, 3)]
adj = lambda p, q: sum(abs(a - b) for a, b in zip(p, q)) == 1
# contacts
CW = []
for i, p in enumerate(W):
    d = [a for a in range(3) if p[a] in (1, 2)][0]; q = list(p); q[d] = 0 if p[d] == 1 else 3; q = tuple(q)
    CW.append((i, iK[(q, (d, 1 if q[d] == 3 else -1))]))
DD = [(i, j) for i in range(24) for j in range(i + 1, 24) if adj(W[i], W[j])]
CC = [(i, j) for i in range(24) for j in range(i + 1, 24) if adj(C[i], C[j])]
WC = [(i, j) for i in range(24) for j in range(24) if adj(W[i], C[j])]
orb = []; S = set(WC)
while S:
    i, j = min(S); o = {(int(g[0][i]), int(g[1][j])) for g in G}; S -= o; orb.append(sorted(o))
assert [len(o) for o in orb] == [24, 24] and len(CW) == 24 and len(DD) == 12 and len(CC) == 24
face = [[2 * i + (p[i] == 3) for i in range(3) if p[i] in (0, 3)][0] for p in C]
same = [(i, j) for i in range(24) for j in range(i + 1, 24) if face[i] == face[j]]
WCs = [sorted({(i, b) for i, j in o for b in range(24) if face[b] == face[j]}) for o in orb]
types = [('cw', 0, 2, False, CW, CW), ('dd', 0, 0, True, DD, DD), ('cc', 1, 1, True, same, CC),
         ('wc1', 0, 1, False, WCs[0], orb[0]), ('wc2', 0, 1, False, WCs[1], orb[1])]
with open(out, 'wb') as f:
    np.array([len(types)], dtype=np.int32).tofile(f)
    for name, s1, s2, un, start, final in types:
        cfg = [(a, b) for a in range(24) for b in range(24) if (a < b if un else True)]
        ix = {c: i for i, c in enumerate(cfg)}
        def act(g):
            r = np.empty(len(cfg), dtype=np.int32)
            for i, (a, b) in enumerate(cfg):
                x, y = int(g[s1][a]), int(g[s2][b])
                if un and x > y: x, y = y, x
                r[i] = ix[x, y]
            return r
        np.array([len(cfg)], dtype=np.int32).tofile(f)
        for g in tw + stab + [rx, ry]: act(g).tofile(f)
        for s in (start, final):
            v = np.zeros(len(cfg), dtype=np.int32); v[[ix[c] for c in s]] = 1; v.tofile(f)
        print(name, 'configurations', len(cfg), 'start', len(start), 'final', len(final))
print('wrote', out)
