"""Rigorous lower bounds on the word mass of each sigma-fixed corner fibre T_q from the E2 census.

For x sigma-fixed, x != e, d(x) <= D <= 35:  N_35(x) >= Nlb(D) = 3 + 2 (Zlb(35 - D) - 1)
  (three geodesics u, sigma u, sigma^2 u; each followed by the empty word or by any identity word z
   of cost <= 35 - D whose first axis differs from the geodesic's last axis: 2/3 of them by sigma-symmetry)
  Zlb(l) = 1 + 6 [l >= 6] + 2 sum_{m=1}^{floor((l-6)/2)} A_m   (words p (A2 B2)^3 p^{-1}, injective).
Cumulative counts n(<=D) of a fibre are bounded below by
  * the exact E2 census for D <= 12, and
  * n_K0(<= D - d0(q)) for the corner-trivial fibre K0 (translates x0 k of a closest x0 in T_q).
Abel summation with Nlb decreasing gives sum_x N(x) >= sum_D L(D) (Nlb(D) - Nlb(D+1)).
"""
import sys, re
from collections import defaultdict
D = 35
s = [0, 9, 27, 27]; E = [0] * (D + 1)
for n in range(1, D + 1):
    tot = s[n] if n <= 3 else 0
    for j in (1, 2, 3):
        if n - j >= 1: tot += s[j] * 2 * E[n - j]
    E[n] = tot
A = [1] + [3 * E[n] for n in range(1, D + 1)]
Lle = sum(A); Nst = 7401196841564901869874093974498574336000000000
FIX = 162 * 264539520 * 459270
Tq = FIX // 162; assert Tq * 162 == FIX
def Zlb(l): return 1 + (6 if l >= 6 else 0) + 2 * sum(A[1:max(0, (l - 6) // 2) + 1])
def Nlb(d): return 3 + 2 * (Zlb(D - d) - 1) if d <= D else 0
rho = Lle / Nst
print("rho = %.10f, |T_q| = %d, threshold 3|T_q| = %.4e, heuristic slack (3-rho)|T_q| = %.4e" % (rho, Tq, 3 * Tq, (3 - rho) * Tq))
for d in (10, 11, 12, 14, 16, 18, 20, 22): print("  Nlb(%d) = %.4e" % (d, Nlb(d)))
fib = {}
for line in open(sys.argv[1]):
    m = re.match(r"([0-9a-f]{15}) +(\d+) (\d) \|(.*)", line)
    if not m: continue
    cnt = {int(a): int(b) for a, b in re.findall(r"d(\d+):(\d+)", m.group(4))}
    fib[m.group(1)] = (int(m.group(2)), int(m.group(3)), cnt)
W = max(max(c) for _, _, c in fib.values())
triv = [k for k, v in fib.items() if v[0] == 0][0]
k0 = fib[triv][2]
def cum(c, d): return sum(v for k, v in c.items() if k <= d)
rows = []
for key, (dc, par, c) in fib.items():
    if key == triv: continue
    d0 = min(c)
    L = {}
    for d in range(0, D + 1):
        L[d] = max(cum(c, min(d, W)), cum(k0, d - d0) if d >= d0 else 0)
    mass = sum(L[d] * (Nlb(d) - Nlb(d + 1)) for d in range(D + 1))
    rows.append((mass, key, dc, par, c))
rows.sort()
print("census radius %d; fibres %d (+ trivial); K0 counts %s" % (W, len(rows), sorted(k0.items())))
print("fibre(corner key) dcor parity | rigorous mass lower bound | /threshold 3|T| | /heuristic slack | census")
for r in rows[:12] + [None] + rows[-5:]:
    if r is None: print("  ..."); continue
    mass, key, dc, par, c = r
    print("%s %2d %d | %.4e | %.4f | %.4f | %s" % (key, dc, par, mass, mass / (3 * Tq), mass / ((3 - rho) * Tq), sorted(c.items())))
odd10 = [r for r in rows if r[2] == 10 and r[3] == 1]
print("odd d_cor=10 fibres (Gemini's T_q*): %d; mass/slack min %.4f max %.4f" % (len(odd10), min(r[0] for r in odd10) / ((3 - rho) * Tq), max(r[0] for r in odd10) / ((3 - rho) * Tq)))
# summary by (dcor, parity)
grp = defaultdict(list)
for r in rows: grp[(r[2], r[3])].append(r[0] / ((3 - rho) * Tq))
print("by (d_cor, parity): count, mass/slack min/max")
for k in sorted(grp): print("  d_cor=%2d par=%d: %3d fibres, mass/slack %.4f .. %.4f, mass/threshold %.4f .. %.4f" % (k[0], k[1], len(grp[k]), min(grp[k]), max(grp[k]), min(grp[k])*(3-rho)/3, max(grp[k])*(3-rho)/3))
