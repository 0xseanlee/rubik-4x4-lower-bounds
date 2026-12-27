# one-variable model: n = S + Poisson(mu) background, S = "survivors". Charlier functions c_k(n)=C_k(n;mu)/k! are positive definite,
# E[c_k | S] = binom(S,k).  Weight g = 1 + sum_{k<=K} a_k c_k - sum_{k>K} b_k c_k >= 0 (b_k>=0), value = E_words[g_low], uniform mean 1.
import numpy as np, sys
from scipy.optimize import linprog
from math import comb, factorial, exp
def charlier(mu,kmax,nmax):
    # c_k(n) = sum_j binom(n,j) (-mu)^(k-j)/(k-j)!
    C=np.zeros((kmax+1,nmax+1))
    for n in range(nmax+1):
        for k in range(kmax+1):
            C[k,n]=sum(comb(n,j)*(-mu)**(k-j)/factorial(k-j) for j in range(0,min(k,n)+1))
    return C
def solve(mu,Lam,K,kmax,nmax,mom=None,pd=True):
    C=charlier(mu,kmax,nmax); 
    m=[Lam**k/factorial(k) for k in range(kmax+1)] if mom is None else mom
    nv=kmax if pd else K
    sc=np.abs(C[1:nv+1]).max(1)
    A=-(C[1:nv+1]/sc[:,None]).T; b=np.ones(nmax+1)
    c=np.array([m[k]/sc[k-1] if k<=K else 0. for k in range(1,nv+1)])
    bd=[(None,None) if k<=K else (None,0) for k in range(1,nv+1)]
    r=linprog(c,A_ub=A,b_ub=b,bounds=bd,method='highs')
    return 1+r.fun if r.status==0 else None
def momentbound(Lam,K,smax=60):
    A=[[1.]*(smax+1)]+[[comb(s,k) for s in range(smax+1)] for k in range(1,K+1)]; b=[1.]+[Lam**k/factorial(k) for k in range(1,K+1)]
    c=np.zeros(smax+1); c[0]=-1
    r=linprog(c,A_eq=np.array(A,float),b_eq=b,bounds=[(0,None)]*(smax+1),method='highs'); return -r.fun
for mu,nmax in ((1,24),(4,24),(12,60)):
    for Lam in (0.95,):
        for K in (1,2,3,4,5):
            print('mu',mu,'nmax',nmax,'Lam',Lam,'K',K,'| low-degree only:',solve(mu,Lam,K,K,nmax,pd=False),'| with PD tail:',solve(mu,Lam,K,min(nmax,24),nmax),'| survivor moment bound',round(momentbound(Lam,K),4),'exp',round(exp(-Lam),4),flush=True)
