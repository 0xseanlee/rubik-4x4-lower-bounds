"""Compare kdp.cpp with the brute-force word enumeration for every product of at most K contacts. usage: check_brute.py kdp types.bin D K"""
import subprocess, sys, itertools
from combine import parse
NAMES = ['cw', 'dd', 'cc', 'wc1', 'wc2']
kdp, types, D, K = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
B = {}
for L in subprocess.run([sys.executable, 'brute_words.py', D], capture_output=True, text=True, check=True).stdout.splitlines()[1:]:
    k, v = L.rsplit(' ', 1); B[eval(k)] = int(v)
bad = n = 0
for k, v in sorted(B.items()):
    if sum(k) > K: continue
    a = [t for t, m in zip(NAMES, k) for _ in range(m)]
    c = parse(subprocess.run([kdp, types, D] + a, capture_output=True, text=True, check=True).stdout.splitlines())[0]
    n += 1; ok = c['sum'] == v; bad += not ok
    if not ok: print('MISMATCH', k, v, c['sum'])
print('D=%s: %d products compared, %d mismatches' % (D, n, bad))
sys.exit(bad > 0)
