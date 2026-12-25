# Stabiliser-chain (7 x 6 x 4) words for the 168 twist-free automorphisms of the Fano plane `lineList`,
# plus a base word for the target class (coset kStar, twist 0). Lean conventions (cornerStepF).
import itertools, json
from collections import deque
D = json.load(open('fano_data.json'))
GP = [[0,1,2,5,3,6,4],[0,2,6,3,4,1,5],[4,1,0,3,6,5,2]]
GO = [[0,0,0,0,0,0,0],[0,2,1,0,0,1,2],[1,0,2,0,2,0,1]]
lines = {tuple(sorted(l)) for l in D['lines']}
TRI = [tuple(t) for t in D['tri']]
cos = [tuple(bool(b) for b in L) for L in D['cosets']]
kS, tS = D['target']; assert tS == 0
def isline(x, y, z): return tuple(sorted((x, y, z))) in lines
def lineset(s): return tuple(isline(s[a], s[b], s[c]) for (a, b, c) in TRI)
aut = [s for s in itertools.permutations(range(7))
       if all(isline(s[x], s[y], s[z]) == isline(x, y, z) for x in range(7) for y in range(7) for z in range(7))]
assert len(aut) == 168
def enc(s, o): return sum(s[c] * 7**c for c in range(7)) + 7**7 * sum(o[c] * 3**c for c in range(7))
def step(s, o, a): return tuple(s[GP[a][c]] for c in range(7)), tuple((o[GP[a][c]] + GO[a][c]) % 3 for c in range(7))
start = (tuple(range(7)), (0,) * 7)
prev = {enc(*start): None}; q = deque([start]); depth = {enc(*start): 0}
while q:
    s, o = q.popleft(); e = enc(s, o)
    for a in range(3):
        x = (s, o)
        for k in (1, 2, 3):
            x = step(*x, a); ex = enc(*x)
            if ex not in prev: prev[ex] = (e, a, k, x); depth[ex] = depth[e] + 1; q.append(x)
print('states', len(prev))
def word(s):
    e = enc(tuple(s), (0,) * 7); w = []
    while prev[e] is not None:
        pe, a, k, _ = prev[e]; w.append((a, k)); e = pe
    w.reverse()
    x = start
    for a, k in w:
        for _ in range(k): x = step(*x, a)
    assert x == (tuple(s), (0,) * 7)
    return w
p0, p1, p2 = 0, 1, 2
assert not isline(p0, p1, p2)
def best(cands): return min((word(s) for s in cands), key=len)
idp = tuple(range(7))
T0 = [[]] + [best([s for s in aut if s[p0] == y]) for y in range(1, 7)]
T1 = [[]] + [best([s for s in aut if s[p0] == p0 and s[p1] == y]) for y in range(7) if y not in (p0, p1)]
off = [y for y in range(7) if not isline(p0, p1, y) and y not in (p0, p1)]
assert off[0] == p2 and len(off) == 4
T2 = [[]] + [best([s for s in aut if s[p0] == p0 and s[p1] == p1 and s[p2] == y]) for y in off[1:]]
fib = [s for s in itertools.permutations(range(7)) if lineset(s) == cos[kS]]
base = best(fib)
def run(w):
    x = start
    for a, k in w:
        for _ in range(k): x = step(*x, a)
    return x
code = lambda s: sum(s[c] * 7**c for c in range(7))
out = {'p': [p0, p1, p2], 'T0': T0, 'T1': T1, 'T2': T2, 'base': base,
       'T0code': [code(run(w)[0]) for w in T0], 'T1code': [code(run(w)[0]) for w in T1],
       'T2code': [code(run(w)[0]) for w in T2], 'basecode': code(run(base)[0])}
# sanity: the 168 products h o b are distinct and all in the target class
seen = set()
for i0 in range(7):
    for i1 in range(6):
        for i2 in range(4):
            h = [run(T0[i0])[0][run(T1[i1])[0][run(T2[i2])[0][c]]] for c in range(7)]
            b = run(base)[0]
            p = tuple(h[b[c]] for c in range(7))
            assert lineset(p) == cos[kS]
            seen.add(p)
assert len(seen) == 168
print('T0', [len(w) for w in T0], 'T1', [len(w) for w in T1], 'T2', [len(w) for w in T2], 'base', len(base))
json.dump(out, open('tower_words.json', 'w'))
