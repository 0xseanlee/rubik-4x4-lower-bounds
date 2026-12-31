"""Independent check of the two-contact sums at D = 35: no symmetry reduction, 63 explicit syllables per axis (model.py), recursion by
last axis, arithmetic modulo two 31-bit primes. usage: indep_check.py outfolder typeA typeB"""
import sys, numpy as np
from combine import parse
from model import *
import io, contextlib, runpy
a, b = sys.argv[2], sys.argv[3]; folder = sys.argv[1]; sys.argv = ['brute_words.py', '0']
with contextlib.redirect_stdout(io.StringIO()): B = runpy.run_path('brute_words.py')
CWs = {(i, j) for i, j in B['CW']}; face = B['face']
def spec(t):          # species, start pairs (piece, piece), final pairs (slot, slot)
    if t == 'cw': return 'WK', sorted(CWs), sorted(CWs)
    if t == 'dd': return 'WW', B['DD'], [(i, j) for i, j in B['DD']] + [(j, i) for i, j in B['DD']]
    if t == 'cc': return 'CC', [(i, j) for i in range(24) for j in range(i + 1, 24) if face[i] == face[j]], B['CC'] + [(j, i) for i, j in B['CC']]
    S = B['WC1'] if t == 'wc1' else B['WC2']
    return 'WC', [(i, q) for i, j in S for q in range(24) if face[q] == face[j]], S
(sa, Sa, Fa), (sb, Sb, Fb) = spec(a), spec(b); sp = sa + sb
pm = {k: perms(k) for k in 'WCK'}; syl = {k: [sylperm(pm[k], ax) for ax in range(3)] for k in 'WCK'}
fa = np.zeros((24, 24), dtype=np.int64); fb = fa.copy()
for i, j in Fa: fa[i, j] = 1
for i, j in Fb: fb[i, j] = 1
phi = np.einsum('ij,kl->ijkl', fa, fb)
if a == b:            # ordered pairs of DIFFERENT contacts: remove the diagonal (same slots, or the same slots in the other order)
    for i, j in Fa: phi[i, j, i, j] = 0; phi[i, j, j, i] = phi[i, j, j, i] if a not in ('dd', 'cc') else 0
same = a == b
start = [(x + y) for x in Sa for y in Sb if not (same and x == y)]
res = {}
for P in (2147483647, 2147483629):
    act = lambda V, s: V[np.ix_(*[syl[sp[z]][s[0]][s[1]][1] for z in range(4)])]
    # A[j][b]: values of sums over words of cost j whose first axis is not b
    A = [[phi] * 3]; tot = phi.copy()
    for j in range(1, 36):
        h = []
        for ax in range(3):
            v = np.zeros_like(phi)
            for q in range(63):
                c = syl['W'][ax][q][0]
                if j >= c: v += act(A[j - c][ax], (ax, q))
            h.append(v % P)
        A.append([(h[1] + h[2]) % P, (h[0] + h[2]) % P, (h[0] + h[1]) % P]); tot = (tot + h[0] + h[1] + h[2]) % P
        if j > 3: A[j - 3] = None
    res[P] = int(sum(int(tot[t]) for t in start) % P)
import os
f = [p for p in ('%s/D35_%s_%s.txt' % (folder, a, b), '%s/D35_%s_%s.txt' % (folder, b, a)) if os.path.exists(p)][0]
s = parse(open(f))[0]['sum']; ok = all(s % P == r for P, r in res.items())
print('%s %s: independent residues %s, kdp integer agrees: %s' % (a, b, res, ok)); sys.exit(not ok)
