#!/usr/bin/env python3
"""Exact counting certificate for a corner coset space C/H (BTM >= 30 with budget 29, SSTM >= 33 with 32).

Independent of agg.cpp, fullf.cpp and GAP: the corner action and the syllable counts are rebuilt from
the sticker model of experiments/exp015_quotient5103/independent_count.py, H is the closure of the
given generators, cosets are enumerated by breadth-first search from the start coset Hx, and all
counts are Python integers.

usage: exact_verify.py HFILE METRIC X [Z]
  HFILE  : one block "H name" followed by generator lines "r0..r6 d0..d6"
           (r[pos] = cubie at pos, d[pos] = twist at pos; product a*b = a then b)
  X, Z   : elements written "rrrrrrr:ddddddd" (start x, optional target z)
"""
import os, sys, io, contextlib
from math import factorial
from collections import Counter
HERE = os.path.dirname(os.path.abspath(__file__)); EXP15 = os.path.join(HERE, '..', 'exp015_quotient5103')
src = open(os.path.join(EXP15, 'independent_count.py')).read()
with contextlib.redirect_stdout(io.StringIO()):
    exec(src.split("# Axis blocks in the frame")[0])
    exec("# " + src.split("# Corner quotient")[1].split("for tracked in range(7):")[0])
    om = open(os.path.join(EXP15, 'other_metrics.py')).read()
    exec(om[om.index("def layersets"):om.index("rest=src")])

def mul(a, b):                     # a then b
    ra, da = a; rb, db = b
    return (tuple(ra[rb[j]] for j in range(7)), tuple((da[rb[j]] + db[j]) % 3 for j in range(7)))
E = (tuple(range(7)), (0,)*7)
# outer-layer quarter turn of axis a as an element: piece at i goes to pm[i], twist dt[i] added
def turn(a):
    pm, dt = act[a]; r = [0]*7; d = [0]*7
    for i in range(7): r[pm[i]] = i; d[pm[i]] = dt[i] % 3
    return (tuple(r), tuple(d))
G = [turn(a) for a in range(3)]
for g in G:                        # order 4, and the state map agrees with the model's move()
    x = E
    for _ in range(4): x = mul(x, g)
    assert x == E
def parse(s):
    r, d = s.split(':'); return (tuple(map(int, r)), tuple(map(int, d)))

lines = [l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('H')]
gens = [(tuple(map(int, l[:7])), tuple(map(int, l[7:14]))) for l in lines if l[0] != 'X']
H = {E}; fr = [E]
while fr:
    nx = []
    for h in fr:
        for g in gens:
            k = mul(g, h)
            if k not in H: H.add(k); nx.append(k)
    fr = nx
H = sorted(H)
assert all(sum(d) % 3 == 0 for _, d in H)
metric = sys.argv[2]; B = {'BTM': 29, 'SSTM': 32}[metric]
x = parse(sys.argv[3]); z = parse(sys.argv[4]) if len(sys.argv) > 4 else None
canon = lambda y: min(mul(h, y) for h in H)            # coset Hy -> its least element
start = canon(x); idx = {start: 0}; order = [start]; nxt = [[] for _ in range(3)]
for s in order:
    for a in range(3):
        t = canon(mul(s, G[a]))
        if t not in idx: idx[t] = len(order); order.append(t)
        nxt[a].append(idx[t])
S = len(order)
assert S * len(H) == factorial(7) * 3**6, (S, len(H))
d, _ = dist(metric); cnt = Counter((c, u[2]) for u, c in d.items() if c)
# inv[a][k][q] = class reached from q by k quarter turns of axis a, inverted (pull back)
inv = [[list(range(S))] for _ in range(3)]
for a in range(3):
    p1 = [0]*S
    for q in range(S): p1[nxt[a][q]] = q
    for _ in range(3): inv[a].append([p1[i] for i in inv[a][-1]])
delta = [1] + [0]*(S-1); av = [[delta]*3]; tot = delta[:]
for m in range(1, B+1):
    Ex = []
    for a in range(3):
        e = [0]*S
        for (c, k), n in cnt.items():
            if c <= m:
                sv, pr = av[m-c][a], inv[a][k]; e = [v + n*sv[pr[i]] for i, v in enumerate(e)]
        Ex.append(e)
    av.append([[u+v for u, v in zip(Ex[(a+1) % 3], Ex[(a+2) % 3])] for a in range(3)])
    if len(av) > 5: av[-6] = None
    tot = [t+u+v+w for t, u, v, w in zip(tot, *Ex)]
F = factorial(24) * (factorial(24) // factorial(4)**6)   # positions per anchored corner state
pop = F * len(H)
lo = min(tot); arg = tot.index(lo)
print(f"{metric} budget {B}: |H| = {len(H)}, classes = {S}, start x = {sys.argv[3]}")
print(f"  total words = {sum(tot)}  (words/N = {sum(tot)/(F*factorial(7)*3**6):.6f})")
print(f"  class population F*|H| = {pop}")
print(f"  minimum class count     = {lo}  at class {order[arg]}")
print(f"  ratio = {lo/pop:.8f};  certifies: {lo < pop};  classes below population: {sum(t < pop for t in tot)}")
if z is not None:
    c = idx[canon(z)]; print(f"  target z = {sys.argv[4]}: count {tot[c]}, ratio {tot[c]/pop:.8f}, below population: {tot[c] < pop}")
