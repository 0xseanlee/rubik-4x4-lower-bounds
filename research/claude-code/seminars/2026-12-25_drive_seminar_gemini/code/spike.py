# Exact check of the identity-spike falsification of the C3-Burnside missing lemma (OBTM, anchored DBL frame).
from fractions import Fraction
import itertools, math
D=35
# canonical OBTM language: syllables = nonempty subsets of the 3 anchored block depths on one axis, 3 angles each;
# cost = number of moves; consecutive syllables on different axes. s(t)=9t+27t^2+27t^3, GF = 1 + 3s/(1-2s).
s=[0,9,27,27]
# E[n] = #words of cost n ending on a FIXED axis (n>=1); A[n] = 3*E[n]
E=[0]*(D+1)
for n in range(1,D+1):
    tot=s[n] if n<=3 else 0           # single syllable
    for j in (1,2,3):
        if n-j>=1: tot+=s[j]*2*E[n-j]  # previous word ends on one of the 2 other axes
    E[n]=tot
A=[1]+[3*E[n] for n in range(1,D+1)]
N=(math.factorial(8)*3**7//24)*math.factorial(24)*(math.factorial(24)//math.factorial(4)**6)
L35=sum(A)
print("N =",N)
print("|L<=35| =",L35, " ratio =", L35/N)
Fix=162*264539520*459270
print("|Fix| =",Fix)
# identity words p r p^-1, r=(A2 B2)^3 over an ordered axis pair (a,b), p ending on the third axis c
Z=6+2*sum(A[m] for m in range(1,15))   # cost 2m+6<=35 -> m<=14
print("Z_lower(e) =",Z, "= %.4e"%Z)
print("3(|Fix|-1)+1 = %.4e"%(3*(Fix-1)+1), "  uniform share 2.257*|Fix| = %.4e"%(L35*Fix/N))
print("R_C3(35) >= Z/(uniform share) = %.3f   (Gemini's threshold 1.329131)"%(Z/(L35*Fix/N)))
print("A_14 = %.4e, sqrt(|L<=35|) = %.4e"%(A[14],math.isqrt(L35)))
for m in (10,11,12,13,14): print(" m",m,"A_m=%.3e"%A[m])
