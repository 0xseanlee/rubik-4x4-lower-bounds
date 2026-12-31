# upper bound for P(X=0) from binomial moments S_0..S_m: exact LP over X in 0..108
import numpy as np
from scipy.optimize import linprog
from math import comb
S=[1,1.03485,0.8473,0.7756,0.9455,1.5581]
for m in range(1,6):
    A=np.array([[comb(k,j)/S[j] for k in range(109)] for j in range(m+1)],float); b=np.ones(m+1)
    c=np.zeros(109); c[0]=-1
    r=linprog(c,A_eq=A,b_eq=b,bounds=(0,None),method='highs'); r2=linprog(-c,A_eq=A,b_eq=b,bounds=(0,None),method='highs')
    sup=[k for k in range(109) if r.x[k]>1e-9] if r.status==0 else None
    print(m, 'P(X=0) <=',-r.fun if r.status==0 else r.message,'  >=',r2.fun if r2.status==0 else r2.message,' support',sup)
