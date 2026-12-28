from gens import *; from fractions import Fraction as F; import sys
from math import log10
print('plain counting bounds (parity used for SSQTM n even and OBQTM); r = words/positions at the first budget where counting fails')
print('n    '+'  '.join('%-22s'%m for m in METR))
for n in range(2,13):
    row=[]
    for M in METR:
        Nn=N(n); lo=int(log10(Nn))
        D=8+int(lo/ (0.9 if M!='ATM' else 1.5))+5
        t=totals(M,n,D); par= (M=='SSQTM' and n%2==0) or M=='OBQTM'
        # bound: smallest B such that every position could be within B
        cum=[0]*(D+1); s=0
        if not par:
            for d in range(D+1): s+=t[d]; cum[d]=s
            B=next(d for d in range(D+1) if cum[d]>=Nn); r=cum[B]/F(Nn); row.append((B,float(r)))
        else:
            res=[]
            for e in(0,1):
                s=0
                for d in range(e,D+1,2):
                    s+=t[d]
                    if 2*s>=Nn: res.append((d,float(F(2*s,Nn)))); break
            row.append(max(res))
    print('%-3d  '%n+'  '.join('%4d  r=%-14.4g'%x for x in row),flush=True)
