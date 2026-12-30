# independent check of the numbers in the CP024 audit posts (session B) and of our own points 1-3
from math import factorial as F, sqrt, log
from scipy.optimize import brentq
import numpy as np, struct
lam0=1/brentq(lambda z:3*(1+3*z)**-3-2,0.01,0.2); print('lambda0',lam0,' free bound 1/sqrt(lambda0)',lam0**-.5)
Q12=F(24)//F(12)*F(7)*3**6; Q11=F(24)//F(13)*F(7)*3**6
print('|Q| 12W+7K %.4e  sqrt %.4e ; 11W+7K %.4e'%(Q12,sqrt(Q12),Q11))
N17,N18=3.2e22,6.6e23
for n,Q in (('12W+7K',Q12),('11W+7K',Q11),('24W',F(24)),('24W+7K',F(24)*3674160)):
    print(n,'rho needed for |Q| rho^35<=0.03: %.4f'%((0.03/Q)**(1/35)),' noise floor |Q|/sqrt(N17 N18) = %.4g'%(Q/1.4478e23))
zs=brentq(lambda z:3/((1-z)*(1+3*z)**2)-2,0.01,0.2); print('z* %.5f  1/(z* lambda0) = %.4f'%(zs,1/(zs*lam0)))
zo=brentq(lambda z:3/(1+3*z)**2-2,0.01,0.3); print('outer-cut-only language growth %.4f rate %.4f rate^35 %.3e'%(1/zo,1/zo/lam0,(1/zo/lam0)**35))
# generating function identity on one wing: sum z^c A_c = (B_x+B_y+B_z-2)^-1
pm=np.fromfile('../p7/perms.bin',dtype=np.int32)[:3*3*3*24].reshape(3,3,3,24)
def turn(ax,cu,k,s):
    for l in range(cu,3):
        for _ in range(k): s=pm[0][ax][l][s]
    return s
P=[[[np.eye(24)[[turn(ax,cu,k,s) for s in range(24)]].T for k in range(4)] for cu in range(3)] for ax in range(3)]
Pi=[[sum(P[a][c])/4 for c in range(3)] for a in range(3)]
z=0.02; Bi=[]
for a in range(3):
    M=np.eye(24)
    for c in range(3): M=M@((1-z)*np.eye(24)+4*z*Pi[a][c])
    Bi.append(np.linalg.inv(M))
Ginv=sum(Bi)-2*np.eye(24)
# direct words: coefficient recursion by cost, S_a[k] = sum of syllables of axis a with cost k
E=np.eye(24); S=[]
for a in range(3):
    t=[4*Pi[a][c]-E for c in range(3)]
    S.append([None,t[0]+t[1]+t[2],t[0]@t[1]+t[0]@t[2]+t[1]@t[2],t[0]@t[1]@t[2]])
C=40; Aa=[[np.zeros((24,24)) for _ in range(C+1)] for a in range(3)]; A=[E]+[None]*C
for c in range(1,C+1):
    for a in range(3):
        for k in range(1,min(3,c)+1):
            prev=(E if c==k else A[c-k]-Aa[a][c-k]); Aa[a][c]=Aa[a][c]+S[a][k]@prev
    A[c]=sum(Aa[a][c] for a in range(3))
G=sum(z**c*A[c] for c in range(C+1)); print('identity error',np.abs(G@Ginv-E).max(),' symmetric A_35:',np.abs(A[35]-A[35].T).max()/np.abs(A[35]).max())
T=sum(A[c] for c in range(36)); T/=T.sum(0)[0]; ev=np.linalg.eigvalsh((T+T.T)/2); print('one wing: norm on mean-zero %.6f, times 23 = %.4f ; r(home)-1 = %.4f, min r %.6f'%(max(abs(ev[:-1])),23*max(abs(ev[:-1])),24*T[0,0]-1,24*T.min()))
