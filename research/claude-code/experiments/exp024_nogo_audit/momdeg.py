# Smallest moment order that can certify P(N=0)>0 for an exactly Poisson(mu) multiplicity law.
# A polynomial p of degree d with p(n)>=0 for all integers n>=1 and E p(N)<0 certifies.  Two families:
#  (a) p(n)=(n-1) q(n)^2 (Stieltjes form, degree 2k+1): exists iff e^{-mu} > lambda_k, the Christoffel number at 0 of nu=(n-1)_+ Poisson
#  (b) integer-sharp LP lower bound is not computed; (a) is therefore an upper bound on the needed order, and
#  (c) any p>=0 on n>=1 with degree d: necessary condition from the Christoffel function of Poisson itself.
from fractions import Fraction
import math, sys
def run(mu,prec=260):
    import mpmath as mp
    mp.mp.dps=prec; mu=mp.mpf(mu); M=int(6*mu+200)
    pm=[mp.e**(-mu)]; 
    for n in range(1,M): pm.append(pm[-1]*mu/n)
    # orthonormal polynomials for weights w_n on points n, by Lanczos/Stieltjes; accumulate p_j(0)^2
    w=[(n-1)*pm[n] if n>=2 else mp.mpf(0) for n in range(M)]
    pts=[n for n in range(M) if w[n]>0]; W=[w[n] for n in pts]
    m0=mp.fsum(W); pprev=[mp.mpf(0)]*len(pts); p=[1/mp.sqrt(m0)]*len(pts); z0prev=mp.mpf(0); z0=1/mp.sqrt(m0); b=mp.mpf(0); s=z0**2; k=0
    while pm[0]*s<=1:
        a=mp.fsum(W[i]*pts[i]*p[i]**2 for i in range(len(pts)))
        r=[(pts[i]-a)*p[i]-b*pprev[i] for i in range(len(pts))]; r0=(0-a)*z0-b*z0prev
        bn=mp.sqrt(mp.fsum(W[i]*r[i]**2 for i in range(len(pts)))); pprev,p=p,[x/bn for x in r]; z0prev,z0=z0,r0/bn; b=bn; s+=z0**2; k+=1
        if k>120: return None
    return 2*k+1
for mu in ('2.0509','2.2571142498','4.8','13.5','17.84','44.77'): print('mu',mu,'P(N=0)=%.3e'%math.exp(-float(mu)),' order 2k+1 that suffices (Stieltjes form):',run(mu),flush=True)
