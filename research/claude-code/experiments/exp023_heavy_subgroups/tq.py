# pair-level (exact 2-body) joint dependencies on the sigma-fixed corner fibres T_q: mean of exp(L) and mean of the linear pair deviation over uniform x in T_q
import numpy as np, itertools, sys
from model import *
rng=np.random.default_rng(7)
D=35; f=open('energy_D35.bin','rb'); face=np.fromfile(f,np.int32,24); K7=np.fromfile(f,np.int32,7); st=np.fromfile(f,np.int32,48).reshape(24,2)
sh=dict(w=(24,24),c=(6,24),k=(7,24),ww=(24,24,24,24),wc=(24,6,24,24),cc=(6,6,24,24),wk=(24,7,24,24),ck=(6,7,24,24),kk=(7,7,24,24)); T={n:np.fromfile(f,np.float64,int(np.prod(s))).reshape(s) for n,s in sh.items()}
sg=lambda p:(p[2],p[0],p[1]); sd=lambda d:((d[0]+1)%3,d[1])
sW=np.array([iW[sg(p)] for p in W]); sC=np.array([iC[sg(p)] for p in C]); sK=np.array([iK[(sg(s[0]),sd(s[1]))] for s in Kst])
def orbs(s):
    seen=set(); r=[]
    for i in range(24):
        if i not in seen: o=[i,s[i],s[s[i]]]; seen|=set(o); r.append(o)
    return np.array(r)
OW,OC=orbs(sW),orbs(sC); sface=np.array([face[sC[np.where(face==k)[0][0]]] for k in range(6)])
# sigma-fixed corner states: sticker permutations commuting with sigma, cubie-consistent, DBL fixed; valid twist via closure of generated group elements
pm=perms('K'); cub={}
for i,s in enumerate(Kst): cub.setdefault(s[0],[]).append(i)
def cyc(c):  # cyclic (chirality-consistent) order of stickers at cubie c
    ch=sum(x==3 for x in c)%2; o=sorted(cub[c],key=lambda i:Kst[i][1][0]); return o if ch else [o[0],o[2],o[1]]
Cy={c:cyc(c) for c in K}; pos={i:(c,j) for c in K for j,i in enumerate(Cy[c])}
orb=[];seen=set()
for c in K:
    if c not in seen: o=[c,sg(c),sg(sg(c))]; seen|=set(o); orb.append(sorted(set(o),key=o.index))
big=[o for o in orb if len(o)==3]; fixc=[o[0] for o in orb if len(o)==1]; urf=[c for c in fixc if c!=(0,0,0)][0]
states=[]
for perm in ((0,1),(1,0)):
  for r0,r1 in itertools.product(range(3),repeat=2):
    for t0,t1,tu in itertools.product(range(3),repeat=3):
      P=np.arange(24); ok=True
      for a,(r,t) in enumerate(((r0,t0),(r1,t1))):
        src=big[a][0]; dst=big[perm[a]][r]; tot=0
        for j in range(3):
            i=Cy[src][j]; z=Cy[dst][(j+t)%3]
            for _ in range(3): P[i]=z; i,z=sK[i],sK[z]
      for j in range(3): P[Cy[urf][j]]=Cy[urf][(j+tu)%3]
      if not np.array_equal(P[sK],sK[P]): continue
      # total twist relative to cyclic positions with reference sticker axis 0
      tw=sum((pos[P[[i for i in cub[c] if Kst[i][1][0]==0][0]]][1]-pos[[i for i in cub[c] if Kst[i][1][0]==0][0]][1]) for c in K)%3
      if tw==0: states.append(P)
print('sigma-fixed corner states',len(states))
S=int(sys.argv[1]) if len(sys.argv)>1 else 40000
idx=np.arange(24)
def sample(n):
    pw=np.argsort(rng.random((n,8)),1); ro=rng.integers(3,size=(n,8)); Wp=np.zeros((n,24),int)
    for o in range(8):
        for j in range(3): Wp[:,OW[o,j]]=OW[pw[:,o],(ro[:,o]+j)%3]
    # centres: orbit o of slots gets sign class; piece i of face kappa -> slot. orbits of pieces map to orbits of slots (labelled lift)
    pc=np.argsort(rng.random((n,8)),1); rc=rng.integers(3,size=(n,8)); Cp=np.zeros((n,24),int)
    for o in range(8):
        for j in range(3): Cp[:,OC[o,j]]=OC[pc[:,o],(rc[:,o]+j)%3]
    return Wp,Cp
iu=np.triu_indices(24,1)
def en(Wp,Cp,P):
    n=len(Wp); e=T['w'][idx,Wp].sum(1)+T['c'][face,Cp].sum(1); a,b=iu; WW_=T['ww'][a,b,Wp[:,a],Wp[:,b]].sum(1); CC_=T['cc'][face[a],face[b],Cp[:,a],Cp[:,b]].sum(1)
    I,J=np.meshgrid(idx,idx,indexing='ij'); I=I.ravel();J=J.ravel(); WC_=T['wc'][I,face[J],Wp[:,I],Cp[:,J]].sum(1); kp=P[K7]
    I,J=np.meshgrid(idx,np.arange(7),indexing='ij'); I=I.ravel();J=J.ravel(); WK_=T['wk'][I,J,Wp[:,I],kp[J]].sum(1)+T['ck'][face[I],J,Cp[:,I],kp[J]].sum(1)
    k0=T['k'][np.arange(7),kp].sum()+sum(T['kk'][p,q,kp[p],kp[q]] for p in range(7) for q in range(p))
    return np.stack([e+WW_,CC_,WC_,WK_,np.full(n,k0)],1)
rho=2.2571142498; Wp,Cp=sample(S); res=[]
for P in states:
    E=en(Wp,Cp,P); L=E.sum(1); m=lambda x:np.exp(x).mean(); res.append((np.array_equal(P,np.arange(24)),m(L),np.exp(L).std()/np.sqrt(S),m(E[:,0]),m(E[:,1]),m(E[:,2]),m(E[:,3]),E[0,4],m(E[:,0]+E[:,3]),L.mean(),L.std(),tuple(P)))
r=np.array([x[1] for x in res]); o=np.argsort(r)
print('mean over T_q of exp(L): min %.4f median %.4f max %.4f (se %.4f); times rho: min %.4f median %.4f ; threshold 3'%(r.min(),np.median(r),r.max(),res[o[0]][2],r.min()*rho,np.median(r)*rho))
for i in list(o[:4])+[o[80]]+list(o[-2:]): x=res[i]; print('identity' if x[0] else 'q',' total %.4f  WW %.4f CC %.4f WC %.4f WK %.4f K %.5f  WW+WK joint %.4f  product %.4f  mean L %.4f sd %.4f'%(x[1],x[3],x[4],x[5],x[6],x[7],x[8],x[3]*x[4]*x[5]*x[6]*np.exp(x[7]),x[9],x[10]))
np.save('tq_res.npy',np.array([[x[1],x[3],x[4],x[5],x[6],x[8]] for x in res]))
