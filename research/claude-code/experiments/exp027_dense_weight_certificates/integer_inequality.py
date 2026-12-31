"""The exact integer inequality for the closed-form weight g(x) = (107 - s)(108 - s)/2, s = 14 n_cw + 12 n_dd + 4 n_cc + 5 (n_wc1 + n_wc2).
Coverage by words of cost <= 35 would give  Sum_w g(w) >= Sum_x g(x).  Both sides are printed as integers.   usage: integer_inequality.py outfolder"""
import sys
from fractions import Fraction
from math import factorial as F
from moments import load
from combine import words
M = load(sys.argv[1]); L = words(35); N = F(7) * 3 ** 6 * F(24) * (F(24) // F(4) ** 6); assert N == 7401196841564901869874093974498574336000000000
wt = (14, 12, 4, 5, 5); e = lambda i: tuple(int(j == i) for j in range(5)); ee = lambda i, j: tuple(int(k == i) + int(k == j) for k in range(5))
def s_moments(z):
    m1 = sum(w * M[e(i)][z] for i, w in enumerate(wt))
    m2 = sum(wt[i] * wt[j] * M[ee(i, j)][z] for i in range(5) for j in range(5)) + sum(w * w * M[e(i)][z] for i, w in enumerate(wt))
    return m1, m2
out = []
for z, T, nm in ((0, L, 'words of cost <= 35'), (1, N, 'physical states')):
    m1, m2 = s_moments(z); g = (107 * 108 - 215 * m1 + m2) / 2; v = g * T; assert v.denominator == 1
    out.append(v.numerator); print('%-20s count %d\n   mean of s %.6f  variance of s %.6f  mean of g %.6f\n   sum of g = %d' % (nm, T, m1, m2 - m1 * m1, g, v))
print('Sum over words / Sum over states = %.10f' % Fraction(out[0], out[1]))
print('ratio of means E_words[g]/E_states[g] = %.10f ; needed < N/|L| = %.10f' % (Fraction(out[0], L) / Fraction(out[1], N), Fraction(N, L)))
print('the inequality Sum_w g(w) < Sum_x g(x), which would prove diameter >= 36, is', out[0] < out[1])
