# Smallest eigenvalue of the word operator T = (1/|L|) sum_{cost<=35} w on small permutation spaces (double precision).
# If T >= -eps on a space, then E_w[P] >= -eps*P(e) for every positive definite function P(x) = <xi, x xi> built from it.
import numpy as np, itertools, sys, time
from scipy.sparse.linalg import LinearOperator, eigsh
pm=np.fromfile('../p7/perms.bin',dtype=np.int32).reshape(3,3,3,24); K7=np.fromfile('../p7/energy_D35.bin',dtype=np.int32)[24:31]
def turn(t,ax,cu,k):
    r=np.arange(24)
    for _ in range(k):
        for l in range(cu,3): r=pm[t][ax][l][r]
    return r
def space(types):
    m=len(types); g=np.indices((24,)*m).reshape(m,-1); idx=np.ravel_multi_index(g,(24,)*m); ok=np.ones(g.shape[1],bool)
    Kset=set()
    for i in range(m):
        for j in range(i):
            if types[i]==types[j]:
                if types[i]==2: ok&=(g[i]//3!=g[j]//3)
                else: ok&=(g[i]!=g[j])
        if types[i]==2: # reachable corner states: orbit of K7[0]
            orb={int(K7[0])}; 
            while True:
                new=set(orb)
                for ax in range(3):
                    for cu in range(3): new|={int(turn(2,ax,cu,1)[x]) for x in orb}
                if new==orb: break
                orb=new
            ok&=np.isin(g[i],list(orb))
    P=np.empty((3,3,4,g.shape[1]),int)
    for ax in range(3):
        for cu in range(3):
            for k in range(4): P[ax,cu,k]=np.ravel_multi_index([turn(types[i],ax,cu,k)[g[i]] for i in range(m)],(24,)*m)
    ren=-np.ones(ok.size,int); ren[ok]=np.arange(ok.sum()); return ren[P[:,:,:,ok]]
def words(P,f,D=35):
    # f: (N,) or (N,r); returns (sum over words cost<=D) f / |L|
    def C(ax,cu,v): return v[P[ax,cu,1]]+v[P[ax,cu,2]]+v[P[ax,cu,3]]
    X=[{0:f} for _ in range(3)]; tot=f.copy(); n=[1.0]; nX={0:1.0}; W=1.0; sc={1:9,2:27,3:27}; E=[{} for _ in range(3)]
    def syl(ax,v):
        t=[C(ax,cu,v) for cu in range(3)]; e2=C(ax,0,t[1])+C(ax,0,t[2]); u=C(ax,1,t[2]); return (t[0]+t[1]+t[2], e2+u, C(ax,0,u))
    for ax in range(3): E[ax][0]=syl(ax,X[ax][0])
    for c in range(1,D+1):
        F=[sum(E[ax][c-k][k-1] for k in (1,2,3) if k<=c) for ax in range(3)]; t=F[0]+F[1]+F[2]; tot=tot+t
        nF=sum(sc[k]*nX[c-k] for k in (1,2,3) if k<=c); W+=3*nF; nX[c]=2*nF
        for ax in range(3): E[ax][c]=syl(ax,t-F[ax]); E[ax].pop(c-3,None)
    return tot/W
for name,ty in (('1 wing',(0,)),('1 centre slot',(1,)),('1 corner',(2,)),('2 wings',(0,0)),('wing+corner',(0,2)),('2 corners',(2,2)),('2 centre slots',(1,1)),('3 wings',(0,0,0)),('2 wings+corner',(0,0,2)),('wing+2 corners',(0,2,2))):
    t0=time.time(); P=space(ty); N=P.shape[3]
    if N<=600:
        M=words(P,np.eye(N)); asy=np.abs(M-M.T).max(); ev=np.linalg.eigvalsh((M+M.T)/2); print('%-16s N=%6d  smallest %.3e  largest %.6f  second %.6f  asym %.1e'%(name,N,ev[0],ev[-1],ev[-2],asy))
    else:
        op=LinearOperator((N,N),matvec=lambda v:words(P,v.ravel()),dtype=float); lo=eigsh(op,k=1,which='SA',return_eigenvectors=False,tol=1e-6,ncv=40,maxiter=60); hi=eigsh(op,k=3,which='LA',return_eigenvectors=False,tol=1e-6); print('%-16s N=%6d  smallest %.3e  largest %s  %.0fs'%(name,N,lo[0],np.round(np.sort(hi)[::-1],6),time.time()-t0))
    sys.stdout.flush()
