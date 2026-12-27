"""Combine the residues printed by kdp.cpp and report exact integers, exact uniform values and the ratio.

usage: ./kdp types.bin 35 cw cw | python3 combine.py
|L<=D| for the block-turn language is recomputed from the syllable recursion (exact integers).
"""
import sys
from fractions import Fraction
from math import prod
from sympy import isprime
P = (1152921504606846883, 1152921504606846869, 1152921504606846803)
assert all(isprime(p) for p in P)
def words(D):
    s = [0, 9, 27, 27]                       # syllables of one axis by cost
    g = [[1, 1, 1]] + [None] * D             # words of cost j whose last axis is not b
    tot = 1
    for j in range(1, D + 1):
        h = [sum(s[c] * g[j - c][b] for c in (1, 2, 3) if j >= c) for b in range(3)]
        g[j] = [h[1] + h[2], h[0] + h[2], h[0] + h[1]]; tot += sum(h)
    return tot
def crt(rs):
    M = prod(P); x = 0
    for p, r in zip(P, rs): q = M // p; x += r * q * pow(q, -1, p)
    return x % M
def parse(lines):
    """list of dicts: types, D, mult, uniform (Fraction), sum (int), queries {name: int}, time"""
    out = []
    for L in lines:
        t = L.split()
        if not t: continue
        if t[0] == 'types':
            i = t.index('D'); cur = dict(types=t[1:i], D=int(t[i+1]), mult=int(t[i+3]), orbits=int(t[t.index('orbits')+1]), start=int(t[t.index('start')+1]), res={}, q={}); out.append(cur)
        elif t[0] == 'uniform':
            cur['uniform'] = sum((Fraction(int(a.split('*')[0]) * int(a.split('*')[1].split('/')[0]), int(a.split('/')[1])) for a in t[1:]), Fraction(0))
        elif t[0] == 'mod': cur['res'][int(t[1])] = int(t[2])
        elif t[0] == 'partial': cur.setdefault('part', {}).setdefault(int(t[1]), {})[int(t[3])] = int(t[4])
        elif t[0] == 'query': cur['q'].setdefault(t[1], {})[int(t[3])] = int(t[4])
        elif t[0] == 'time': cur['time'] = t[1]
    M = prod(P)
    for c in out:
        # Tot <= |L<=D| and the sum runs over at most `start` tuples, so the residues determine the integer
        if set(c['res']) == set(P):
            assert c['start'] * words(c['D']) < M
            c['sum'] = crt([c['res'][p] for p in P]); assert c['sum'] <= c['start'] * words(c['D'])
        c['P'] = {d: crt([v[p] for p in P]) for d, v in c.get('part', {}).items() if set(v) == set(P)}
        c['Q'] = {k: crt([v[p] for p in P]) for k, v in c['q'].items() if set(v) == set(P)}
    return out
if __name__ == '__main__':
    for c in parse(sys.stdin):
        L = words(c['D']); s = Fraction(c['sum'], L)
        print('%-28s D=%d  sum=%d  E_w=%.8f  E_u=%.8f  (each /mult %d: %.8f, %.8f)  orbits %d  time %s' % (' '.join(c['types']), c['D'], c['sum'], s, c['uniform'], c['mult'], s / c['mult'], c['uniform'] / c['mult'], c['orbits'], c.get('time')))
