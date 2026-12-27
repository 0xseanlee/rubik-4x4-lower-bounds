"""Tables for sample_contacts.cpp: 63 syllables per axis as slot permutations (wings, centres, corner stickers), and contact lists."""
import numpy as np, itertools, sys
from model import *
import runpy
sys.argv = ['brute_words.py', '0']
import io, contextlib
with contextlib.redirect_stdout(io.StringIO()): B = runpy.run_path('brute_words.py')
out = '/dev/stdout' if len(sys.argv) < 1 else None
def write(path):
    with open(path, 'wb') as f:
        for a in range(3):
            for c in (1, 2, 3):
                S = [P for cc, P in B['syl'][a] if cc == c]; assert len(S) == [0, 9, 27, 27][c]
                for P in S:
                    # inverse maps: new[slot] = old[inv[slot]]
                    for z in range(3):
                        inv = np.empty(24, dtype=np.uint8); inv[P[z]] = np.arange(24); inv.tofile(f)
        cw = np.array(B['CW'], dtype=np.uint8); dd = np.array(B['DD'], dtype=np.uint8); cc = np.array(B['CC'], dtype=np.uint8)
        w1 = np.array(B['WC1'], dtype=np.uint8); w2 = np.array(B['WC2'], dtype=np.uint8)
        for t in (cw, dd, cc, w1, w2): t.tofile(f)
        partner_k = np.zeros(24, dtype=np.uint8); partner_w = np.zeros(24, dtype=np.uint8)
        for i, j in B['CW']: partner_k[i] = j
        for i, j in B['DD']: partner_w[i] = j; partner_w[j] = i
        c1 = np.array([B['WF'][0][i] for i in range(24)], dtype=np.uint8); c2 = np.array([B['WF'][1][i] for i in range(24)], dtype=np.uint8)
        face = np.array(B['face'], dtype=np.uint8)
        cub = np.array([K.index(s[0]) for s in Kst], dtype=np.uint8); 
        for t in (partner_k, partner_w, c1, c2, face, cub): t.tofile(f)
        # corner twist: sticker -> sticker of the same cubie one place on (cyclic, right-handed)
        tw = np.zeros(24, dtype=np.uint8)
        for i, (p, (ax, s)) in enumerate(Kst):
            sgn = [1 if p[k] == 3 else -1 for k in range(3)]; step = 1 if sgn[0] * sgn[1] * sgn[2] == 1 else -1
            b = (ax + step) % 3; tw[i] = iK[(p, (b, sgn[b]))]
        tw.tofile(f)
import os
write(os.environ.get('OUT', 'sampler.bin'))
