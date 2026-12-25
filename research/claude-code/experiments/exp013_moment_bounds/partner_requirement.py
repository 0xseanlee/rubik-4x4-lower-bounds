"""CLAUDE_EXP_013 (part 2): exact LP values as fractions, and the partner-certificate requirement.

(1) Exact LP optimum (CLAUDE_PROOF_003, Theorem 3) for Poisson-model moments with mu = 2, as a fraction.
(2) Partner certificates (CLAUDE_PROOF_003, Lemma 4.1): |R| = sum_w 1/n(w) <= sum_w 1/k(w) whenever
    k(w) <= n(w) is a certified lower bound on the multiplicity of the coset of w.  If certification can
    only ever establish min(n, k) (at most k-1 partners per element), the best possible bound is
    |W| * E[1/min(M, k)], where M is the size-biased multiplicity of a uniformly random element of W.
    In the Poisson(mu) model M = 1 + Poisson(mu).  These are MODEL computations (CONJ_005), not facts
    about the cube.
"""
import math, sys
from fractions import Fraction as Fr
from moment_lp import exact_simplex_max

def lp_exact(mu, r, nmax):
    A = [[Fr(1)] * (nmax + 1)]; b = [Fr(1)]
    for k in range(1, r + 1):
        A.append([Fr(math.comb(m, k)) for m in range(nmax + 1)]); b.append(Fr(mu) ** k / math.factorial(k))
    return exact_simplex_max([Fr(0)] + [Fr(1)] * nmax, A, b)

if __name__ == "__main__":
    for nmax in (20, 40, 80):
        v = lp_exact(2, 5, nmax); print(f"mu=2, r=5, n_max={nmax}: LP optimum = {v} = {float(v):.9f}")
    for nmax in (20, 40, 80, 160):
        v = lp_exact(2, 4, nmax); print(f"mu=2, r=4, n_max={nmax}: LP optimum = {v} = {float(v):.9f}")
    for nmax in (20, 40, 80):
        v = lp_exact(2, 3, nmax); print(f"mu=2, r=3, n_max={nmax}: LP optimum = {v}")
    for mu in (Fr(2050926, 10**6), Fr(225711425, 10**8)):
        for r in (3, 4, 5):
            for nmax in (40, 160):
                v = lp_exact(mu, r, nmax); print(f"mu={float(mu)}, r={r}, n_max={nmax}: LP optimum = {float(v):.9f}{' (exactly 1)' if v == 1 else ''}")
    print()
    for name, mu in (("OBTM 35 labeled ball (CONJ_003)", 2.0), ("OBTM 35 pruned words", 2.050926), ("OBTM 35 canonical words", 2.25711425),
                     ("BTM 30 best fiber labeled (extrapolated)", 12.5)):
        p = [math.exp(-mu)]
        for j in range(1, 400): p.append(p[-1] * mu / j)
        row = []
        for k in (1, 2, 3, 4, 5, 8, 10**9):
            e = sum(p[j] / min(j + 1, k) for j in range(400))
            row.append(f"k={'inf' if k > 10**6 else k}: {mu * e:.4f}")
        print(f"{name}, mu={mu}: best bound |R|/N with at most k-1 certified partners per element -> " + "; ".join(row))
