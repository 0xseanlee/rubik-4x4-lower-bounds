"""Compare the partial sums (budgets 3..7) printed by the D = 35 production runs of kdp.cpp with an exhaustive enumeration.
usage: check_enum.py outfolder D enumfile [D enumfile ...]"""
import sys, glob, os
import numpy as np
from combine import parse, words
NAMES = ['cw', 'dd', 'cc', 'wc1', 'wc2']; runs = [parse(open(f))[0] for f in sorted(glob.glob(os.path.join(sys.argv[1], 'D35_*.txt')))]
bad = tot = 0
for D, f in zip(sys.argv[2::2], sys.argv[3::2]):
    A = np.loadtxt(f, dtype=np.int64); n, m = A[:, :5], A[:, 5]; assert m.sum() == words(int(D))
    for c in runs:
        v = np.ones(len(n), dtype=object)
        for i, t in enumerate(NAMES):
            for r in range(c['types'].count(t)): v = v * (n[:, i] - r)
        e = int((v * m.astype(object)).sum()); tot += 1; ok = c['P'][int(D)] == e; bad += not ok
        if not ok: print('MISMATCH', D, c['types'], e, c['P'][int(D)])
    print('D=%s: %d words, %d products compared, mismatches so far %d' % (D, m.sum(), len(runs), bad))
sys.exit(bad > 0)
