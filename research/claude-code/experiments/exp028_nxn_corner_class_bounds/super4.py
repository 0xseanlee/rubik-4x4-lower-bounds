# 4x4x4 with all 24 centres distinguishable ("supercube"), modulo rotations: N = 7! 3^6 (24!)^2/2.  Same words, same corner classes; only the class size changes.
from gens import *; from fractions import Fraction as F
Nl=f(7)*3**6*f(24)**2//2; print('labelled positions',Nl, 'ratio to coloured', Nl//N(4))
for M in METR:
    t=totals(M,4,60); par=M in('SSQTM','OBQTM')
    if not par:
        s=0
        for d in range(61):
            s+=t[d]
            if s>=Nl: print(f'{M:6s} counting bound {d}, words/positions at {d}: {float(F(s,Nl)):.4f}'); break
    else:
        res=[]
        for e in(0,1):
            s=0
            for d in range(e,61,2):
                s+=t[d]
                if 2*s>=Nl: res.append((d,float(F(2*s,Nl)))); break
        print(f'{M:6s} counting bound {max(res)[0]} (length parity), ratio {max(res)[1]:.4f}; other parity {min(res)}')
