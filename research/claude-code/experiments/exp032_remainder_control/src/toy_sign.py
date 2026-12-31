# Toy model of the high-order remainder: M independent "contacts", uniform probability u, word density r = prod(1 + s (1_e/u - 1)).
# Best certificate value min E_w-bound[h] over weights h(n) >= 0, E_u[h]=1, when only orders <= j0 are known exactly:
#  (a) no information on higher orders (h must have degree <= j0), (b) higher orders known to be >= 0 for positive-definite terms, (c) in addition upper bounds K^(j-j0) times the true value.
import numpy as np, sys
from math import comb
from scipy.optimize import linprog
from mpmath import mp, mpf
mp.dps=60
def kraw(M,u):
    a=1/mpf(u)-1; P=[[mpf(0)]*(M+1) for _ in range(M+1)]
    for n in range(M+1):
        c=[mpf(0)]*(M+1); 
        for i in range(n+1):
            for l in range(M-n+1): c[i+l]+=comb(n,i)*a**i*comb(M-n,l)*(-1)**l
        for j in range(M+1): P[j][n]=c[j]
    return P,a
for M,u,x in ((24,1/24,1.0),(36,1/23,1.0)):
    P,a=kraw(M,u); s=x/M; w=[mpf(comb(M,n))*mpf(u)**n*(1-mpf(u))**(M-n) for n in range(M+1)]; norm=[comb(M,j)*a**j for j in range(M+1)]
    rho=[mpf(s)**j*norm[j] for j in range(M+1)]   # E_w[P_j]
    # variables y_n = w_n h(n) >= 0 ; coefficient of h: hhat_j = sum_n y_n P_j(n)/norm_j ; contribution of order j to E_w[h]: hhat_j*rho_j = s^j sum_n y_n P_j(n)
    C=np.array([[float(P[j][n]*mpf(s)**j) for n in range(M+1)] for j in range(M+1)])  # contribution matrix
    sc=np.array([max(1.0,float(sum(abs(P[j][n])*mpf(s)**j for j in range(M+1)))) for n in range(M+1)]) # column scaling
    A0=np.ones(M+1)/sc
    r=[float(sum(P[j][n]*mpf(s)**j for j in range(M+1))) for n in range(M+1)]
    print('M=%d u=%.4f x=%.2f  true density at n=0: %.4f, uniform mean of n %.2f'%(M,u,x,r[0],M*u))
    for j0 in range(1,8):
        out=[]
        for mode in ('poly','sign','K=3','K=10'):
            # y>=0, sum y =1. minimise sum_{j<=j0} contrib + (positive parts for j>j0)*K^(j-j0)
            nv=M+1; hi=list(range(j0+1,M+1)); c=(C[:j0+1].sum(0)/sc).tolist(); Aeq=[A0.tolist()]; beq=[1.0]; Aub=[];bub=[]
            if mode=='poly': 
                for j in hi: Aeq.append((C[j]/sc/np.abs(C[j]/sc).max()).tolist()); beq.append(0.0)
            elif mode=='sign':
                for j in hi: Aub.append((C[j]/sc/np.abs(C[j]/sc).max()).tolist()); bub.append(0.0)
            else:
                K=float(mode[2:]); extra=len(hi); c=c+[K**(j-j0) for j in hi]; Aeq=[A0.tolist()+[0]*extra]
                for t,j in enumerate(hi): row=(C[j]/sc).tolist()+[0]*extra; row[nv+t]=-1; Aub.append(row); bub.append(0.0)
            res=linprog(c,A_ub=Aub or None,b_ub=bub or None,A_eq=Aeq,b_eq=beq,bounds=(0,None),method='highs')
            out.append('%s %s'%(mode,'%.4f'%res.fun if res.status==0 else 'st%d'%res.status))
        print('  exact orders <=',j0,'|',' | '.join(out)); sys.stdout.flush()
