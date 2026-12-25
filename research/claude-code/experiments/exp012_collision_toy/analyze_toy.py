"""CLAUDE_EXP_012 analysis: exact moment certificates on the toy collision testbed.

Input: the output of toy.cpp (exact multiplicity histograms m_y(D) over all coloured states).
For every radius D it computes, in exact integer/rational arithmetic:
  * mean, variance and the dispersion index Var/Mean of the multiplicity m_y(D)
    (Poisson: 1; binomial(24, q): 1 - q);
  * the support |ball_Y(D)| (truth) and Poisson / independent-lift predictions;
  * the best upper bound on the support that ANY certificate could derive from the exact
    binomial moments S_1..S_r alone (exact LP, CLAUDE_PROOF_003 section 3), with the a priori
    multiplicity cap n_max = 24 (the true fiber size) and with n_max = 60 (mimicking the real
    problem, where the cap |H| is astronomically larger than the mean multiplicity).
Usage: python3 analyze_toy.py toy_output.txt [Dlist]
"""
import sys, math, re
from fractions import Fraction as Fr
sys.path.insert(0, __file__.rsplit('/', 2)[0] + '/exp013_moment_bounds')
from moment_lp import exact_simplex_max

def lp_support(sk, r, nmax):
    A = [[Fr(1)] * (nmax + 1)]; b = [Fr(1)]
    for k in range(1, r + 1):
        A.append([Fr(math.comb(m, k)) for m in range(nmax + 1)]); b.append(sk[k])
    v = exact_simplex_max([Fr(0)] + [Fr(1)] * nmax, A, b)
    return v

def main():
    txt = open(sys.argv[1]).read()
    Ds = [int(x) for x in sys.argv[2].split(',')] if len(sys.argv) > 2 else None
    hist = {}
    for m in re.finditer(r'^D=(\d+): ((?:\d+ ?){25})$', txt, re.M):
        hist[int(m.group(1))] = [int(v) for v in m.group(2).split()]
    for D in sorted(hist):
        h = hist[D]; NY = sum(h); S1 = sum(m * c for m, c in enumerate(h))
        if S1 == 0: continue
        mean = Fr(S1, NY); ex2 = Fr(sum(m * m * c for m, c in enumerate(h)), NY); var = ex2 - mean * mean
        supp = Fr(NY - h[0], NY)
        print(f"D={D}: |Y|={NY}, mean multiplicity {float(mean):.6f}, variance {float(var):.6f}, dispersion Var/Mean {float(var/mean):.4f} "
              f"(binomial(24,mean/24): {1-float(mean)/24:.4f}); support {float(supp):.8f}; Poisson 1-e^-mean {1-math.exp(-float(mean)):.8f}; "
              f"uncovered actual/Poisson = {float(1-supp)/math.exp(-float(mean)):.4g}")
        if Ds is None or D not in Ds: continue
        sk = [Fr(0)] * 26
        for k in range(1, 25): sk[k] = Fr(sum(math.comb(m, k) * c for m, c in enumerate(h)), NY)
        for nmax in (24, 60):
            row = []; first = None
            rmax = (24 if D >= 8 else 12) if nmax == 24 else 8
            for r in range(1, rmax + 1):
                v = lp_support(sk, r, nmax)
                if v < 1 and first is None: first = r
                row.append(f"r={r}:{float(v):.8f}" if D >= 8 else f"r={r}:{float(v):.6f}")
            print(f"   exact LP max support from S_1..S_r, n_max={nmax}: " + " ".join(row) + f"   (truth {float(supp):.8f}; first r with LP < 1: {first})")
if __name__ == "__main__":
    main()
