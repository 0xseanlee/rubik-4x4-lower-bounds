# M/M/infinity toy: matches n, stationary Poisson(mu), each match survives one cost unit with prob r; Charlier c_k eigenvalue r^k.
# LP(m,K): min E_prefix[H], H degree<=K polynomial, H(n) >= (A_m g)(n), g>=0, E_u g = 1. Words: survivors Poisson(Lam) at time 35.
import numpy as np, sys
from scipy.optimize import linprog
from math import comb, factorial, exp
def pois(mu,k): return exp(-mu)*mu**k/factorial(k)
def kernel(mu,q,nmax):   # from n: Bin(n,q)+Poisson(mu(1-q))
    P=np.zeros((nmax+1,nmax+1)); po=[pois(mu*(1-q),k) for k in range(nmax+1)]
    for n in range(nmax+1):
        for s in range(n+1):
            b=comb(n,s)*q**s*(1-q)**(n-s)
            P[n,s:]+=b*np.array(po[:nmax+1-s])
    return P
def val(mu,r,Lam,m,K,nmax=45):
    q=r**m; A=kernel(mu,q,nmax); u=np.array([pois(mu,k) for k in range(nmax+1)])
    Lp=Lam/q  # survivors at prefix end
    # prefix law: Poisson(Lp + mu(1-?)): in toy the words law is Poisson(mu+Lam) at the end; at time 35-m: Poisson(mu+Lam/q)
    pp=np.array([pois(mu+Lp,k) for k in range(nmax+1)])
    # variables: g(n)>=0 (nmax+1), h_0..h_K free (in scaled monomials)
    x=(np.arange(nmax+1)/nmax)
    V=np.array([x**k for k in range(K+1)]).T
    c=np.concatenate([np.zeros(nmax+1),pp@V])
    Aub=np.hstack([A,-V]); bub=np.zeros(nmax+1)
    Aeq=np.concatenate([u,np.zeros(K+1)])[None]; 
    R=linprog(c,A_ub=Aub,b_ub=bub,A_eq=Aeq,b_eq=[1],bounds=[(0,None)]*(nmax+1)+[(None,None)]*(K+1),method='highs')
    return R.fun if R.status==0 else None
for mu in (12,5.6):
    print('mu',mu)
    for K in (2,4,6):
        print(' K',K,[ (m,None if (v:=val(mu,0.87,0.95,m,K)) is None else round(v,4)) for m in (0,2,4,6,8,10,12,16,20)],flush=True)
