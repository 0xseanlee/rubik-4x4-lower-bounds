"""Per-axis syllable tables for the n x n x n cube modulo whole-cube rotation, six metrics + ATM.
K[cost][r] = number of nonidentity same-axis products of that minimal cost whose far face turns by r relative to the anchored face."""
from math import comb, factorial as f
from functools import lru_cache
from itertools import product
METR=['SSTM','OBTM','BTM','SSQTM','OBQTM','BQTM','ATM']
q=[0,1,2,1]
def multin(n,ms):
    r=f(n)
    for m in ms: r//=f(m)
    return r
@lru_cache(None)
def table(metric,n):
    K={}
    def add(c,r,k):
        if c>0 and k: K.setdefault(c,[0]*4)[r]+=k
    if metric in('SSTM','SSQTM'):          # layer exponents d_1=0,...,d_n=r modulo constants
        for r in range(4):
            for m in product(range(n-1),repeat=3):
                m0=n-2-sum(m)
                if m0<0: continue
                k=multin(n-2,(m0,)+m); c=[m0+1,m[0],m[1],m[2]]; c[r]+=1
                cost=(n-max(c)) if metric=='SSTM' else min(sum(c[j]*q[(j+s)%4] for j in range(4)) for s in range(4))
                add(cost,r,k)
    else:                                   # interface differences delta in Z4^(n-1)
        for n1 in range(n):
            for n2 in range(n-n1):
                for n3 in range(n-n1-n2):
                    n0=n-1-n1-n2-n3
                    k=multin(n-1,(n0,n1,n2,n3)); r=(n1+2*n2+3*n3)%4
                    if metric=='OBTM': c=n1+n2+n3
                    elif metric=='OBQTM': c=n1+2*n2+n3
                    elif metric=='ATM': c=1 if n1+n2+n3 else 0
                    elif metric=='BTM':
                        best=0                 # largest number of disjoint zero-sum groups
                        for a in range(min(n1,n3)+1):
                            x,y=n1-a,n3-a
                            for b in range(0,n2//1+1):           # b twos used with pairs 1,1,2 or 3,3,2
                                for b1 in range(b+1):
                                    b3=b-b1
                                    if 2*b1>x or 2*b3>y: continue
                                    g=a+b+(n2-b)//2+(x-2*b1)//4+(y-2*b3)//4
                                    best=max(best,g)
                        c=n1+n2+n3-best
                    elif metric=='BQTM':
                        c=min(max(n1-b+2*a+3*e, n3-e+2*(n2-a)+3*b) for a in range(n2+1) for b in range(n1+1) for e in range(n3+1))
                    add(c,r,k)
    return K
def N(n):
    c=f(24); v=f(24)//f(4)**6
    if n%2==0: k=n//2-1; return f(7)*3**6*c**k*v**(k*k)
    k=(n-3)//2; return f(8)*3**7*f(12)*2**10*c**k*v**((n-1)*(n-3)//4)
def totals(metric,n,D):
    K=table(metric,n); s=[sum(K.get(c,[0]*4)) for c in range(max(K)+1)]
    out=[0]*(D+1); out[0]=1; g=[0]*(D+1); g[0]=1
    # x[j] = words of exact cost j ending on one given axis; g = not ending there
    x=[0]*(D+1)
    for j in range(1,D+1):
        x[j]=sum(s[c]*g[j-c] for c in range(1,min(j,len(s)-1)+1)); g[j]=2*x[j]; out[j]=3*x[j]
    return out
if __name__=='__main__':
    # brute check of the tables for n=3,4,5 by BFS over the generators of each metric
    from collections import deque
    for n in (3,4,5):
        for M in METR:
            gens=[]
            for l in range(n):
                for h in range(l,n):
                    if (l,h)==(0,n-1): continue
                    if M in('SSTM','SSQTM') and l!=h: continue
                    if M in('OBTM','OBQTM') and not(l==0 or h==n-1): continue
                    for t in (1,2,3):
                        if t==2 and M.endswith('QTM'): continue
                        gens.append(tuple(t if l<=i<=h else 0 for i in range(n)))
            if M=='ATM': gens=[g for g in product(range(4),repeat=n)]
            nrm=lambda e: tuple((x-e[0])%4 for x in e)
            dist={(0,)*n:0}; dq=deque(dist)
            while dq:
                u=dq.popleft()
                for g in gens:
                    v=nrm(tuple(a+b for a,b in zip(u,g)))
                    if v not in dist: dist[v]=dist[u]+1; dq.append(v)
            K={}
            for v,c in dist.items():
                if c: K.setdefault(c,[0]*4)[v[-1]]+=1
            assert K==table(M,n),(n,M,K,table(M,n))
    print('tables agree with BFS for n=3,4,5, all metrics')
