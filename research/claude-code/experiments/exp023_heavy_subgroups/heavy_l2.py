# Exact lower bounds for the squared L2 norm (chi^2 + 1) of the word density on intermediate quotients, from heavy classes.
# If words of a set S (mass s = |S|/|L|) all land in c of M equal classes, then E_u[R^2] >= s^2 * M / c  (Cauchy-Schwarz).
from fractions import Fraction as F
from math import factorial as f
def ser(a,D):                      # coefficients of 1/(1-3a/(1+a)) = (1+a)/(1-2a): words with alternating axes, syllable series a
    A=[0]*(D+1)
    for k,v in a.items(): A[k]=v
    w=[0]*(D+1); w[0]=1
    for d in range(1,D+1): w[d]=(A[d])+2*sum(A[k]*w[d-k] for k in range(1,d+1))
    return w
D=35; full=sum(ser({1:9,2:27,3:27},D)); assert full==16705346856578305514404373714537038078964105920
outer=sum(ser({1:6,2:9},D))        # blocks of depth 1 and 3 only: face turns of the 3x3x3 in the anchored frame
J=sum(ser({1:3},D))                # blocks of depth 2 only: the 2x2x2 block subgroup
N=7401196841564901869874093974498574336000000000
match=f(24)//(2**12*f(12)); cen=f(24)//f(4)**6; wings=f(24); corn=f(7)*3**6
print('|L| =',full,' outer-only words =',outer,' mass %.3e'%(outer/full),'; block-subgroup words =',J,' mass %.3e'%(J/full))
def rep(name,cnt,M,c): print('%-62s M = %.3e  classes hit <= %d  E_u[R^2] >= %.3e   (noise M/|L| = %.1e)'%(name,M,c,float(F(cnt,full)**2*F(M,c)),M/full))
rep('centres by axis, axis-preserving words (axissub.py)',6*0 or int(round(1.0654e-4*full)),f(24)//f(8)**3,6)
rep('wing matchings (edge pairs), outer-only words',outer,match,1)
rep('coloured centres, outer-only words',outer,cen,24)
rep('wing matchings x coloured centres, outer-only words',outer,match*cen,24)
rep('labelled wings x corners, outer-only words (exact orbit |G3|/12)',outer,wings*corn,43252003274489856000//12)   # exact group order, exp033_symmetric_targets/src/orbit.py; until 2026-12-31 the weaker bound 24*|G3| stood here
rep('all positions, block-subgroup words',J,N,corn)
