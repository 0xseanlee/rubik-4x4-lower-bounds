# independent check of the 4-piece class (w12,w18,w8,k3): syllable by syllable, permutations from integer rotations of cubie coordinates, no plane factorisation, no use of perms.bin
import numpy as np, itertools, time
t0=time.time()
def rot(a,p):
    b,c=(a+1)%3,(a+2)%3; q=list(p); q[b]=3-p[c]; q[c]=p[b]; return tuple(q)
def dr(a,d):
    ax,s=d; b,c=(a+1)%3,(a+2)%3
    return d if ax==a else ((c,s) if ax==b else (b,-s))
cub=list(itertools.product(range(4),repeat=3)); ne=lambda p:sum(x in(0,3) for x in p)
W=[p for p in cub if ne(p)==2]; K=[p for p in cub if ne(p)==3]; Ks=[(p,(ax,1 if p[ax]==3 else -1)) for p in K for ax in range(3)]
K7=[i for i,s in enumerate(Ks) if s[1][0]==0 and s[0]!=(0,0,0)]   # same reference stickers as energy.py: x-axis sticker of the 7 free corners
iW={p:i for i,p in enumerate(W)}; iK={s:i for i,s in enumerate(Ks)}
def act(kind,a,t):
    r=np.empty(24,int)
    for i in range(24):
        if kind=='W':
            p=W[i]
            for _ in range(t[p[a]]): p=rot(a,p)
            r[i]=iW[p]
        else:
            p,d=Ks[i]
            for _ in range(t[p[a]]): p,d=rot(a,p),dr(a,d)
            r[i]=iK[(p,d)]
    return r
syl=[]
for a in range(3):
    for t in itertools.product(range(4),repeat=3):
        if t==(0,0,0): continue
        T=(0,)+t; c=sum(T[i]!=T[i-1] for i in (1,2,3)); syl.append((a,c,act('W',a,T),act('K',a,T)))
o=(12,18,8,K7[3]); N=24**4; st=np.zeros(N); st[((o[0]*24+o[1])*24+o[2])*24+o[3]]=1
g=np.arange(24); idx=[]
for a,c,pw,pk in syl:
    A=(pw[:,None]*24+pw[None,:]).reshape(-1); B=(pw[:,None]*24+pk[None,:]).reshape(-1); idx.append((a,c,A,B))
D=35; F=[[None]*(D+1) for _ in range(3)]; tot=[st.copy()]+[None]*D; Z=np.zeros(N)
for a in range(3): F[a][0]=Z
acc=st.copy(); words=1.0
for d in range(1,D+1):
    new=[np.zeros((576,576)) for _ in range(3)]
    for a,c,A,B in idx:
        if c>d: continue
        src=(tot[d-c]-F[a][d-c]).reshape(576,576)      # words not ending with axis a; pulling with s sums over s^-1, same set
        new[a]+=src[A][:,B]
    for a in range(3): F[a][d]=new[a].reshape(-1)
    tot[d]=F[0][d]+F[1][d]+F[2][d]; acc+=tot[d]; words+=tot[d].sum()
    if d>=4: tot[d-4]=None; [F[a].__setitem__(d-4,None) for a in range(3)]
Q=24*23*22*21; r=acc[acc>0]/words*Q; print('words %.12e'%words,'reached',(acc>0).sum(),'min %.6f max %.4f'%(r.min(),r.max()),'%.0f s'%(time.time()-t0))
