# Exact check of BARRIER_005 Theorem 3 (junction trees give nothing) and of the triangle exception, by exact construction / a certificate, in rationals.
from fractions import Fraction as F
import itertools, random
random.seed(5); th=F(2,5)
def marg(R,keep,sizes):
    d={}; n=F(1)
    for i,s in enumerate(sizes):
        if i not in keep: n*=s
    for x,v in R.items(): k=tuple(x[i] for i in keep); d[k]=d.get(k,0)+v/n
    return d
bad=0
for trial in range(300):
    sizes=(random.randint(2,4),random.randint(2,4),random.randint(2,4)); pts=list(itertools.product(*map(range,sizes)))
    w=[F(random.randint(0,9)) for _ in pts]; m=sum(w)/len(w)
    if m==0: continue
    R={p:v/m for p,v in zip(pts,w)}; A=marg(R,(0,1),sizes); B=marg(R,(1,2),sizes)
    lam=min(list(A.values())+list(B.values())); 
    if lam<th: # mix with uniform until every class of both quotients has ratio >= theta (no single class certifies)
        t=(1-th)/(1-lam); R={p:1+t*(v-1) for p,v in R.items()}; A=marg(R,(0,1),sizes); B=marg(R,(1,2),sizes)
    S=marg(R,(1,),sizes); D=lambda v:(v-th)/(1-th)
    Rp={p:th+(1-th)*(D(A[p[0],p[1]])*D(B[p[1],p[2]])/D(S[p[1],]) if D(S[p[1],])!=0 else 0) for p in pts}
    assert min(Rp.values())>=th and marg(Rp,(0,1),sizes)==A and marg(Rp,(1,2),sizes)==B; bad+=min(R.values())<th
print('chain (K,W),(W,C): 300 random exact cases, a density >= theta with the same two pair marginals always exists; original density went below theta in',bad)
# triangle: R=1-eps(ab+bc+ca), all pair classes >= 3/4, but g=(a+b+c)^2>=0 uses only pair marginals and has ratio 1/2: with theta in (1/2,3/4) no density >= theta exists
eps=F(1,4); pts=list(itertools.product((1,-1),repeat=3)); R={p:1-eps*(p[0]*p[1]+p[1]*p[2]+p[0]*p[2]) for p in pts}; g={p:F(sum(p))**2 for p in pts}
print('triangle: pair minima',min(sum(R[p] for p in pts if p[i]==s and p[j]==t)/2 for i,j in ((0,1),(1,2),(0,2)) for s in (1,-1) for t in (1,-1)),' ratio of g:',sum(R[p]*g[p] for p in pts)/sum(g.values()))
