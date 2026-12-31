"""E3a: exact Burnside calibration on the 2x2x2 (anchored DBL frame).

Group elements are permutations of the 24 corner facelets.  Moves: R, U, F (x, y, z = +1 layers),
angles 1, 2, 3.  Canonical language: consecutive syllables on different axes.
sigma: C3 rotation about the DBL-URF diagonal; tau_k: the three mirror planes containing it.
For every state x and every cost D: N_D(x) = number of canonical words of cost <= D evaluating to x.
"""
import itertools, sys, numpy as np

pos = [p for p in itertools.product((-1, 1), repeat=3)]
fac = [(p, a) for p in pos for a in range(3)]          # facelet: corner position, normal axis
fidx = {f: i for i, f in enumerate(fac)}

def rot(a):
    # +90 degrees about axis a (right hand)
    b, c = (a + 1) % 3, (a + 2) % 3
    def r(v):
        w = list(v); w[b], w[c] = -v[c], v[b]; return tuple(w)
    return r

def move_perm(a):
    r = rot(a); out = []
    for (p, n) in fac:
        if p[a] == 1:
            e = [0, 0, 0]; e[n] = p[n]
            e2 = r(tuple(e)); n2 = [i for i in range(3) if e2[i] != 0][0]
            out.append(fidx[(r(p), n2)])
        else:
            out.append(fidx[(p, n)])
    return np.array(out, dtype=np.int64)

def lin_perm(M):
    out = []
    for (p, n) in fac:
        q = tuple(int(x) for x in M @ np.array(p))
        e = np.zeros(3, int); e[n] = p[n]; e2 = M @ e
        n2 = int(np.nonzero(e2)[0][0]); out.append(fidx[(q, n2)])
    return np.array(out, dtype=np.int64)

ID = np.arange(24)
Q = [move_perm(a) for a in range(3)]
MOVES = []  # (axis, angle, perm)
for a in range(3):
    p = ID.copy()
    for k in (1, 2, 3):
        p = Q[a][p]; MOVES.append((a, k, p.copy()))

P = np.array([[0, 0, 1], [1, 0, 0], [0, 1, 0]])        # sigma: e_x -> e_y -> e_z
SIG = lin_perm(P); SIGi = np.argsort(SIG)
MIR = []
for (i, j) in ((0, 1), (1, 2), (0, 2)):
    M = np.eye(3, dtype=int); M[[i, j]] = M[[j, i]]
    MIR.append(lin_perm(M))
# reference facelet of each movable corner (normal axis 0), anchor excluded
ref = [fidx[(p, 0)] for p in pos if p != (-1, -1, -1)]
anchor = [fidx[((-1, -1, -1), a)] for a in range(3)]

def key(G):  # G: (n,24) facelet images
    k = np.zeros(len(G), dtype=np.int64)
    for f in ref: k = (k << 5) | G[:, f]
    return k

# BFS over the group
start = ID[None, :]
states = [start]; keys = key(start); seen = {int(keys[0])}
frontier = start
while len(frontier):
    nxt = []
    for (_, _, m) in MOVES:
        nxt.append(m[frontier])
    nxt = np.concatenate(nxt); nk = key(nxt)
    nk, ui = np.unique(nk, return_index=True); nxt = nxt[ui]
    mask = np.array([int(k) not in seen for k in nk]); nxt = nxt[mask]; nk = nk[mask]
    seen.update(int(k) for k in nk); states.append(nxt); frontier = nxt
S = np.concatenate(states); K = key(S); order = np.argsort(K); S = S[order]; K = K[order]
n = len(S); print("states", n)
assert n == 3674160 and all((S[:, f] == f).all() for f in anchor)
T = np.stack([np.searchsorted(K, key(m[S])) for (_, _, m) in MOVES], axis=1)  # T[x, move]
assert (K[T] == np.stack([key(m[S]) for (_, _, m) in MOVES], axis=1)).all()
