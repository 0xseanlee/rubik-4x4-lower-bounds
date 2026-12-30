import numpy as np
from scipy.optimize import linprog
from math import comb
p=[0.4307,0.3052,0.1522,0.0643,0.0265,0.0112,0.0050,0.0023,0.0011,0.0006,0.0003,0.0002]
for cut in (12,9,7):
    q=np.array(p[:cut]); S=[sum(comb(k,j)*q[k] for k in range(len(q))) for j in range(9)]
    print('histogram cut at',cut,'S=',[round(x,4) for x in S])
    for m in range(2,9):
        A=np.array([[comb(k,j)/S[j] for k in range(109)] for j in range(m+1)],float)
        c=np.zeros(109); c[0]=-1
        r=linprog(c,A_eq=A,b_eq=np.ones(m+1),bounds=(0,None),method='highs')
        print('   degree',m,'P(X=0) <= %.5f'%(-r.fun) if r.status==0 else r.message)
