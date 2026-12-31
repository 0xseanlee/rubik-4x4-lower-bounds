"""Check the states printed by witness.cpp with the geometric model of brute_words.py: each line must be a legal position of the
anchored cube (wing permutation; four centres of each colour; corner stickers moving in triples, anchor corner home, total twist 0)
and must have the stated contact counts.  usage: check_witness.py file [file ...]"""
import sys, io, contextlib, runpy
import numpy as np
files = sys.argv[1:]; sys.argv = ['brute_words.py', '0']
with contextlib.redirect_stdout(io.StringIO()): B = runpy.run_path('brute_words.py')
Kst, face = B['Kst'], B['face']; CWs, DDs = set(B['CW']), set(B['DD']); WF = B['WF']
cub = [s[0] for s in Kst]
def twist(s):     # position of the sticker in the cyclic order of its corner, starting from the y sticker (the order depends on the corner's hand)
    p, (ax, _) = s; hand = 1
    for a in range(3): hand *= 1 if p[a] == 3 else -1
    return (hand * (ax - 1)) % 3
def legal_corners(k):   # k[slot sticker] = piece sticker
    home, tot = {}, 0
    if sorted(k) != list(range(24)): return False
    for j, q in enumerate(k):
        if home.setdefault(cub[j], cub[q]) != cub[q]: return False
        if (twist(Kst[j]) - twist(Kst[q])) % 3 != (twist(Kst[[i for i in range(24) if cub[i] == cub[j]][0]]) - twist(Kst[k[[i for i in range(24) if cub[i] == cub[j]][0]]])) % 3: return False
        if Kst[q][1][0] == 1: tot += twist(Kst[j])     # where the y sticker of each piece sits
    return tot % 3 == 0 and any(all(k[i] == i for i in range(24) if cub[i] == c) for c in set(cub))
def counts(w, col, k):
    return (sum((w[i], k[j]) in CWs for i, j in B['CW']), sum(tuple(sorted((w[i], w[j]))) in DDs for i, j in B['DD']),
            sum(col[i] == col[j] for i, j in B['CC']), sum(col[j] == WF[0][w[i]] for i, j in B['WC1']), sum(col[j] == WF[1][w[i]] for i, j in B['WC2']))
# the twist rule is tested first on random words
rng = np.random.default_rng(5); k = np.arange(24)
for _ in range(2000):
    a = rng.integers(3); s = B['syl'][a][rng.integers(63)]; k = k[s[1][2]]; kk = list(map(int, k))
    home = {}; assert all(home.setdefault(cub[j], cub[q]) == cub[q] for j, q in enumerate(kk)); assert sum(twist(Kst[j]) for j, q in enumerate(kk) if Kst[q][1][0] == 1) % 3 == 0
bad = tot = 0
for f in files:
    for l in open(f):
        t, w, c, k = [list(map(int, x.split())) for x in l.split('|')]; tot += 1
        ok = sorted(w) == list(range(24)) and all(c.count(z) == 4 for z in range(6)) and legal_corners(k) and list(counts(w, c, k)) == t
        bad += not ok
        if not ok: print('BAD', t, counts(w, c, k), legal_corners(k))
print('%d witnesses checked, %d bad' % (tot, bad)); sys.exit(bad > 0)
