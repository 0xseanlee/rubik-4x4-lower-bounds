# Does the SOS / overlapping-marginal certificate go beyond single quotients?  Exact toy check, and exact statement of the moment no-go counterexample.
import numpy as np, itertools
from fractions import Fraction as Fr
# (1) Gemini "moment no-go": claims no moment inequality on N can prove P(N=0)>0 when E[N]>=1. Counterexample, exact.
N={0:Fr(1,4),3:Fr(3,4)}; m=[sum(p*Fr(k)**j for k,p in N.items()) for j in range(4)]
# E[(N-1)(N-3)^2] = m3 -7 m2 +15 m1 -9 uses only moments 1..3; it is >= 0 for every variable with N>=1
val=m[3]-7*m[2]+15*m[1]-9; print('E N =',m[1],' E[(N-1)(N-3)^2] =',val,' (<0, so N>=1 everywhere is impossible)')
# (2) overlapping pair marginals beat every single pair quotient: x in {+-1}^3, uniform; density R = 1 - eps*(ab+bc+ca)
eps=Fr(1,4); pts=list(itertools.product((1,-1),repeat=3)); e2=lambda p:p[0]*p[1]+p[1]*p[2]+p[0]*p[2]; R={p:1-eps*e2(p) for p in pts}
pc=min(sum(R[p] for p in pts if p[i]==s and p[j]==t)/2 for i,j in ((0,1),(1,2),(0,2)) for s in (1,-1) for t in (1,-1))
g={p:Fr(sum(p))**2 for p in pts}   # (a+b+c)^2 = 3 + 2(ab+bc+ca): needs only the three pair marginals
print('eps',eps,'min over pair-quotient classes',pc,' SOS ratio from the same pair marginals',sum(R[p]*g[p] for p in pts)/sum(g.values()),' joint quotient',min(R.values()))
