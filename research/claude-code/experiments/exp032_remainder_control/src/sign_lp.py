# How much does the sign rule add on two-piece clusters when only one-piece marginals are used exactly (k = 1)?
# poly: min E_w[h] over h >= 0 in V_{<=1};  sign: h = h1 - sum_i c_i phi_i, c_i >= 0, phi_i = |Q| <delta_q, Pi_i delta_o> on the irreducible parts of V_{>1}
# (with rot: also phi built from the 24 rotated home placements is not used here);  true: min r.
import numpy as np, sys
src=open('signrule.py').read().split("for name,ty in")[0]; exec(src)
from scipy.optimize import linprog
pick=[((0,0),(0,6)),((0,0),(0,1)),((0,0),(0,7)),((0,2),(6,1)),((0,2),(0,1)),((0,2),(7,1))]
def states(types):
    m=len(types); g=np.indices((24,)*m).reshape(m,-1); return g
for ty,pc in pick:
    P=space(ty); N=P.shape[3]
    # recover the coordinates of the admissible states
    g=np.indices((24,)*2).reshape(2,-1); ok=np.ones(576,bool)
    if ty==(0,0): ok&=(g[0]!=g[1])
    else:
        orb={int(K7[0])}
        while True:
            new=set(orb)
            for ax in range(3):
                for cu in range(3): new|={int(turn(2,ax,cu,1)[x]) for x in orb}
            if new==orb: break
            orb=new
        ok&=np.isin(g[1],list(orb))
    g=g[:,ok]; o=[pc[0],pc[1] if ty[1]==0 else int(K7[pc[1]])]; i0=int(np.where((g[0]==o[0])&(g[1]==o[1]))[0][0])
    T=words(P,np.eye(N)); r=N*T[i0]
    A=np.concatenate([np.array([(g[0]==s) for s in np.unique(g[0])]),np.array([(g[1]==s) for s in np.unique(g[1])])]).astype(float).T # one-piece functions
    U,S,_=np.linalg.svd(A,full_matrices=False); U=U[:,S>1e-9]; Pi=np.eye(N)-U@U.T
    # split V_{>1} into irreducible parts with the commuting swap (two wings: symmetric / antisymmetric)
    if ty==(0,0):
        sw=np.array([int(np.where((g[0]==g[1][i])&(g[1]==g[0][i]))[0][0]) for i in range(N)]); Sg=np.eye(N)[sw]; parts=[Pi@(np.eye(N)+Sg)/2,Pi@(np.eye(N)-Sg)/2]
    else: # corner orientation classes: 21-dimensional corner space = positions(7) x twist(3) -> only the full part is used
        parts=[Pi]
    phi=[N*p[i0] for p in parts]
    B=U; nb=B.shape[1]; res=[]
    for ph in ([],phi):
        c=np.concatenate([B.T@r/N,np.zeros(len(ph))]); Aub=-np.concatenate([B]+[-p[:,None] for p in ph],axis=1); Aeq=np.concatenate([B.mean(0),[p.mean() for p in ph]])[None]
        s=linprog(c,A_ub=Aub,b_ub=np.zeros(N),A_eq=Aeq,b_eq=[1],bounds=[(None,None)]*nb+[(0,None)]*len(ph),method='highs'); res.append((s.fun,[float('%.3g'%x) for x in s.x[nb:]]) if s.status==0 else (s.message,))
    main=B@(B.T@r); print(ty,pc,'N=%d true min r %.4f | min of the <=1-body truncation %.4f | poly %.4f | sign %.4f  c=%s'%(N,r.min(),main.min(),res[0][0],res[1][0],res[1][1])); sys.stdout.flush()
