"""Best non-negative polynomial weight of degree <= K in the contact counts, with an exact rational certificate.

minimise E_words[H]  subject to  E_uniform[H] = 1,  H(n) >= 0 for every integer point n of the box
[0,24]x[0,12]x[0,24]x[0,24]x[0,24] (a superset of the count vectors of physical states).
Dual: a measure nu >= 0 on the box with  int m dnu = E_words[m] - c E_uniform[m]  for every monomial m of degree <= K.
The floating LP only proposes the active points. The exact step solves the square system for H and nu in rationals and
checks H >= 0 on the whole box and nu >= 0 exactly. H and nu then prove that c is the optimum over the box.
usage: lp_contacts.py folder K [channels] [out.json] [points.txt]     channels e.g. cw,dd,cc,wc  (wc = both types, used symmetrically)
With points.txt (count vectors of states that are known to exist) the constraints are imposed on those points only. Then nu proves
c <= E_words[H] / E_uniform[H] for EVERY polynomial H of degree <= K that is >= 0 on physical states, and H is only an auxiliary.
"""
import sys, json, itertools, time
import numpy as np
from fractions import Fraction
from math import comb
from scipy.optimize import linprog
from moments import load
folder, K = sys.argv[1], int(sys.argv[2])
ch = (sys.argv[3] if len(sys.argv) > 3 else 'cw,dd,cc,wc').split(',')
M = load(folder)
use = [('cw' in ch), ('dd' in ch), ('cc' in ch), ('wc' in ch), ('wc' in ch)]
BOX = [24, 12, 24, 24, 24]
rng = [range(BOX[i] + 1) if use[i] else range(1) for i in range(5)]
# basis: products of binomials C(n_i, k_i), symmetrised over the exchange of wc1 and wc2
exps = [k for k in itertools.product(range(K + 1), repeat=5) if sum(k) <= K and all(use[i] or not k[i] for i in range(5)) and k[3] >= k[4]]
def fact(k):
    r = 1
    for a in k:
        for i in range(2, a + 1): r *= i
    return r
def mom(k, z):   # E[ prod C(n_i,k_i) ] summed over the wc1/wc2 orbit
    s = Fraction(0)
    for q in {k, k[:3] + (k[4], k[3])}:
        key = q if q in M else q[:3] + (q[4], q[3])
        s += M[key][z] / fact(q)
    return s
Ew = [mom(k, 0) for k in exps]; Eu = [mom(k, 1) for k in exps]
pts = np.array(list(itertools.product(*rng)), dtype=np.int64)
pts = pts[pts[:, 3] >= pts[:, 4]]
if len(sys.argv) > 5:
    pts = np.loadtxt(sys.argv[5], dtype=np.int64)[:, :5]; pts[:, 3:] = -np.sort(-pts[:, 3:], axis=1); pts = np.unique(pts, axis=0)
def binom_col(n, a): 
    r = np.ones(len(n), dtype=np.int64)
    for i in range(a): r = r * (n - i) // (i + 1)
    return r
def basis(P):    # exact integers
    B = {(i, a): binom_col(P[:, i], a) for i in range(5) for a in range(K + 1)}
    cols = []
    for k in exps:
        c = np.zeros(len(P), dtype=np.int64)
        for q in {k, k[:3] + (k[4], k[3])}:
            t = np.ones(len(P), dtype=np.int64)
            for i in range(5): t = t * B[i, q[i]]
            c += t
        cols.append(c)
    return np.stack(cols, 1)
t0 = time.time(); A = basis(pts); print('K', K, 'channels', ch, 'basis', len(exps), 'box points', len(pts), 'build %.1fs' % (time.time() - t0), flush=True)
# scaling: whiten the basis with a typical-point sample so that the LP is well conditioned
mu = np.array([1.1, .57, 3.2, 4.1, 4.1]); wt = np.exp(-(((pts - mu) ** 2) / (4 * (mu + 1))).sum(1))
G = (A * wt[:, None]).T @ A.astype(float) / wt.sum(); d = np.sqrt(np.diag(G)); w_, V_ = np.linalg.eigh(G / d[:, None] / d[None]); T = (V_ / np.sqrt(np.maximum(w_, 1e-14))) / d[:, None]
AT = A @ T; ew = np.array([float(x) for x in Ew]) @ T; eu = np.array([float(x) for x in Eu]) @ T
act = np.unique(np.concatenate([np.argsort(-wt)[:min(400, len(pts))], np.random.default_rng(1).integers(0, len(pts), 1500)]))
rs = np.maximum(1.0, np.abs(AT).max(1))
for it in range(60):
    R = linprog(ew, A_ub=-(AT[act] / rs[act, None]), b_ub=np.zeros(len(act)), A_eq=eu[None], b_eq=[1], bounds=[(None, None)] * len(exps), method='highs')
    if R.status != 0: print('status', R.status, R.message); act = np.unique(np.concatenate([act, np.random.default_rng(it + 5).integers(0, len(pts), 3000)])); continue
    v = (AT @ R.x) / rs; bad = np.argsort(v)[:300]; bad = bad[v[bad] < -1e-10]
    if len(bad) == 0: break
    act = np.unique(np.concatenate([act, bad]))
print('float optimum %.8f after %d rounds, %.1fs' % (R.fun, it + 1, time.time() - t0), flush=True)
nu = -R.ineqlin.marginals; sup = act[np.argsort(-nu)][:np.sum(nu > 1e-9 * nu.max())]
print('support size', len(sup), 'unknowns', len(exps))
# exact step: H vanishes on the support, E_u[H] = 1; nu solves the moment equations together with c
def solve(Mx, rhs):   # exact Gaussian elimination (rows x cols, unique solution required)
    m = [list(r) + [b] for r, b in zip(Mx, rhs)]; n = len(Mx[0]); r = 0; piv = []
    for c in range(n):
        p = next((i for i in range(r, len(m)) if m[i][c] != 0), None)
        if p is None: return None
        m[r], m[p] = m[p], m[r]; q = m[r][c]; m[r] = [x / q for x in m[r]]
        for i in range(len(m)):
            if i != r and m[i][c] != 0: f = m[i][c]; m[i] = [x - f * y for x, y in zip(m[i], m[r])]
        piv.append(c); r += 1
    if any(any(x != 0 for x in row[:-1]) is False and row[-1] != 0 for row in m[r:]): return None
    return [m[i][-1] for i in range(n)]
S = A[sup]
# dual: unknown nu_i (support), c :  sum nu_i m(n_i) + c Eu = Ew
rows = [[Fraction(int(S[i, j])) for i in range(len(sup))] + [Eu[j]] for j in range(len(exps))]
sol = solve(rows, Ew)
if sol is None: print('dual system not solvable exactly with this support'); sys.exit(1)
nuq, c = sol[:-1], sol[-1]; assert all(x >= 0 for x in nuq), 'negative dual weight'
print('exact optimum c = %.10f   rho*c = %.8f' % (c, c * Fraction(16705346856578305514404373714537038078964105920, 7401196841564901869874093974498574336000000000)))
# primal: H on the basis, H(sup)=0, Eu.H=1
rowsP = [[Fraction(int(x)) for x in S[i]] for i in range(len(sup))] + [Eu]; h = solve(rowsP, [Fraction(0)] * len(sup) + [Fraction(1)])
if h is None: print('primal not unique for this support'); sys.exit(1)
den = 1
from math import gcd
for x in h: den = den * x.denominator // gcd(den, x.denominator)
H = [int(x * den) for x in h]; g0 = 0
for x in H: g0 = gcd(g0, x)
H = [x // g0 for x in H]
val = (A.astype(object) @ np.array(H, dtype=object)); mn = min(val); print('integer H: max |coefficient| has %d digits; min over the box = %d; zeros %d' % (len(str(max(abs(x) for x in H))), mn, int(np.sum(val == 0))))
assert mn >= 0
ew_, eu_ = sum(Fraction(a) * b for a, b in zip(H, Ew)), sum(Fraction(a) * b for a, b in zip(H, Eu)); assert ew_ / eu_ == c
if len(sys.argv) > 4:
    json.dump(dict(K=K, channels=ch, exponents=exps, H=[str(x) for x in H], c=str(c), c_float=float(c), support=[[int(z) for z in pts[i]] for i in sup], nu=[str(x) for x in nuq]), open(sys.argv[4], 'w'), indent=0)
print('EXACT CERTIFICATE OK  %.1fs' % (time.time() - t0))
