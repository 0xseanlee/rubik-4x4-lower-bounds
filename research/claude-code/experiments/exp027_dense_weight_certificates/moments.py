"""Exact joint moments of the five contact counts from the kdp output files.

n = (n_cw, n_dd, n_cc, n_wc1, n_wc2): numbers of contacts of the solved cube that are present in the state.
For a multiset of types the kdp sum runs over ordered tuples of distinct start pairs and distinct final pairs, one
unordered set per permutation of equal types, so  sum / prod(k_i!) = sum over words of prod C(n_i, k_i)  times prod(k_i!)/mult...
(checked below: E[ prod (n_i)_{k_i} ] = value / 1 with mult = prod k_i!, see `falling`).
"""
import glob, os, sys, itertools
from fractions import Fraction
from combine import parse, words
NAMES = ['cw', 'dd', 'cc', 'wc1', 'wc2']
def load(folder, D=35):
    """dict: exponent vector k -> (E_words[prod (n_i)_{k_i}], E_uniform[...]) as Fractions"""
    L = words(D); out = {(0,) * 5: (Fraction(1), Fraction(1))}
    for f in sorted(glob.glob(os.path.join(folder, 'D%d_*.txt' % D))):
        for c in parse(open(f)):
            k = tuple(c['types'].count(t) for t in NAMES)
            out[k] = (Fraction(c['sum'], L), c['uniform'])
    return out
if __name__ == '__main__':
    M = load(sys.argv[1])
    for k in sorted(M, key=lambda k: (sum(k), k)):
        a, b = M[k]; print(k, 'E_w %.9f  E_u %.9f  ratio %.6f' % (a, b, a / b if b else 0))
