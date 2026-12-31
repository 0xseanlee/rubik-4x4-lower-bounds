import numpy as np
from math import factorial
P=[int(x) for x in open('primes.txt').read().split()]; A=[np.fromfile('cm_%d.bin'%p,np.uint64) for p in P]; M=P[0]*P[1]*P[2]; F=factorial(24)**2//24**6
def crt(i):
    x=0
    for p,a in zip(P,A):
        m=M//p; x+=int(a[i])*m*pow(m,-1,p)
    return x%M
def up(i):
    return crt(i)
# candidates for the minimum: use double-precision pattern through approximate reconstruction of all states is expensive; reconstruct all with float mixed radix
a0,a1,a2=[a.astype(object) for a in (A[0][:0],A[1][:0],A[2][:0])]
def mixed(idx):
    r0=A[0][idx].astype(object); r1=A[1][idx].astype(object); r2=A[2][idx].astype(object); i01=pow(P[0],-1,P[1]); i2=pow(P[0]*P[1],-1,P[2])
    v1=((r1-r0)*i01)%P[1]; x=r0+v1*P[0]; v2=((r2-x)*i2)%P[2]; return x+v2*(P[0]*P[1])
n=len(A[0]); best=None; tot=0; below=0
for s in range(0,n,200000):
    v=mixed(np.arange(s,min(n,s+200000))); tot+=int(v.sum()); below+=int((v<F).sum()); j=int(v.argmin())
    if best is None or v[j]<best[0]: best=(int(v[j]),s+j)
print('F =',F); print('exact minimum number of path classes over one corner state: %d at state %d = %.8f F'%(best[0],best[1],best[0]/F)); print('exact total: %d ; mean %.8f F ; states with fewer classes than positions: %d'%(tot,tot/n/F,below)); print('state 5103: %d = %.8f F'%(crt(5103),crt(5103)/F)); print('modulus bits',M.bit_length())
# total by scalar recursion (no corner condition), exact integers
G={'d':[1,9,249,1071,1578,972,216],'s':[0,18,93,1116,1681,972,216],'e':[1,18,255,1062,1572,972,216]}; nk=[0,9,37,2]; f=[0]*31
from fractions import Fraction as Fr
g=[Fr(0)]*31
for c in range(1,31):
    t=Fr(0)
    for k in range(1,min(3,c)+1):
        for q in range(0,min(6,c-k)+1):
            r=c-k-q
            t+=nk[k]*(G['e'][q] if r==0 else (G['s'][q]+2*G['d'][q])*g[r])
    g[c]=t
total=sum(3*g[c]*G['e'][q] for c in range(1,31) for q in range(0,min(6,30-c)+1))+4096
print('scalar recursion total:',total,' equal:',total==tot)
