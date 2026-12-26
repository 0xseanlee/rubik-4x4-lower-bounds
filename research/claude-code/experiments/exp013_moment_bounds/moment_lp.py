"""CLAUDE_EXP_013: how many exact collision moments would a moment certificate need?

Setting (CLAUDE_PROOF_003): cosets C with multiplicities n_C (labeled elements, or words, per
position); s = #{C : n_C >= 1} is the number of positions reached; S_k = sum_C binom(n_C, k).
Normalise by the number of cosets: x_n = fraction of cosets with multiplicity n.

For given exact values s_k = S_k/|Omega| (k = 1..r) the largest support compatible with them is
the linear program
    maximise 1 - x_0   subject to  sum_n x_n = 1,  sum_n x_n binom(n,k) = s_k (k <= r),  x >= 0,
over multiplicities n = 0..n_max.  Every certificate that uses only S_1..S_r (and the bound
n_C <= n_max) can do no better than this optimum.  A certificate proves "some position is not
reached" iff its bound is < 1.

The moments are taken from the Poisson(mu) model (the random-coset heuristic, CLAUDE_CONJ_005):
s_k = mu^k / k!.  This is a MODEL INPUT, not a measured value.  The script reports, for each mu
and r: the Bonferroni bound (odd r: upper bound), the LP optimum, and the relative accuracy
with which every S_k would have to be known for the order-r Bonferroni bound to stay below 1.
"""
import math, sys
from fractions import Fraction as Fr

def exact_simplex_max(c, A, b):
    """maximise c.x subject to A x = b, x >= 0, in exact rational arithmetic (two-phase, Bland's rule).
    Returns the optimum (Fraction) or None if infeasible."""
    m, n = len(A), len(A[0])
    # make b >= 0
    A = [row[:] for row in A]; b = b[:]
    for i in range(m):
        if b[i] < 0: A[i] = [-v for v in A[i]]; b[i] = -b[i]
    # tableau with artificials
    T = [A[i] + [Fr(1) if j == i else Fr(0) for j in range(m)] + [b[i]] for i in range(m)]
    basis = [n + i for i in range(m)]
    def pivot(r, col):
        pv = T[r][col]; T[r] = [v / pv for v in T[r]]
        for i in range(m):
            if i != r and T[i][col] != 0:
                f = T[i][col]; T[i] = [vi - f * vr for vi, vr in zip(T[i], T[r])]
        basis[r] = col
    def run(cost, allowed):
        while True:
            # reduced costs: cost_j - sum_i cost_basis_i * T[i][j]
            cb = [cost[bj] for bj in basis]
            enter = None
            for j in allowed:
                if j in basis: continue
                rc = cost[j] - sum(cb[i] * T[i][j] for i in range(m))
                if rc > 0: enter = j; break           # Bland: smallest index
            if enter is None: return
            best = None
            for i in range(m):
                if T[i][enter] > 0:
                    ratio = T[i][-1] / T[i][enter]
                    if best is None or ratio < best[0] or (ratio == best[0] and basis[i] < basis[best[1]]): best = (ratio, i)
            if best is None: raise RuntimeError("unbounded")
            pivot(best[1], enter)
    cost1 = [Fr(0)] * n + [Fr(-1)] * m
    run(cost1, list(range(n + m)))
    if sum(T[i][-1] for i in range(m) if basis[i] >= n) != 0: return None
    # drive remaining artificials out of the basis where possible
    for i in range(m):
        if basis[i] >= n:
            for j in range(n):
                if T[i][j] != 0: pivot(i, j); break
    cost2 = list(c) + [Fr(0)] * m
    run(cost2, list(range(n)))
    x = [Fr(0)] * n
    for i in range(m):
        if basis[i] < n: x[basis[i]] = T[i][-1]
    return sum(ci * xi for ci, xi in zip(c, x))

def bonferroni(mu, r):
    return sum((-1) ** (k + 1) * mu ** k / math.factorial(k) for k in range(1, r + 1))

def lp_bound(mu, r, nmax):
    """exact LP optimum; mu is converted to an exact rational (decimal value as given)"""
    muq = Fr(str(mu))
    A = [[Fr(1)] * (nmax + 1)]; b = [Fr(1)]
    for k in range(1, r + 1):
        A.append([Fr(math.comb(m, k)) for m in range(nmax + 1)])
        b.append(muq ** k / math.factorial(k))
    c = [Fr(0)] + [Fr(1)] * nmax                 # maximise the support 1 - x_0
    v = exact_simplex_max(c, A, b)
    return float("nan") if v is None else float(v)

def main():
    cases = [("OBTM 35, labeled ball (extrapolated, CONJ_003)", 2.0),
             ("OBTM 35, relation-pruned words (exact count)", 2.050926),
             ("OBTM 35, canonical words (exact count)", 2.25711425),
             ("BTM 30 best fiber, labeled ball (extrapolated)", 12.5),
             ("BTM 30 best fiber, canonical words (exact count)", 17.84381166)]
    for name, mu in cases:
        truth = 1 - math.exp(-mu)
        print(f"\n{name}: mu = {mu}; Poisson-model support = 1 - e^-mu = {truth:.6f}")
        print(" r | Bonferroni U_r | exact LP optimum (n_max=40) | exact LP (n_max=80) | sum_k<=r S_k (abs. terms) | tolerance for U_r < 1")
        for r in range(1, 13 if mu < 5 else 41):
            U = bonferroni(mu, r)
            absum = sum(mu ** k / math.factorial(k) for k in range(1, r + 1))
            tol = (1 - U) / absum if (r % 2 == 1 and U < 1) else float("nan")
            if mu < 5 or r % 4 == 1 or r in (35, 37, 39):
                lp60 = lp_bound(mu, r, 40) if r <= 9 else float("nan")
                lp120 = lp_bound(mu, r, 80) if r <= 9 else float("nan")
                print(f"{r:2d} | {U: .6e} | {lp60:.6f} | {lp120:.6f} | {absum:.4e} | {tol:.3e}")
if __name__ == "__main__":
    main()
