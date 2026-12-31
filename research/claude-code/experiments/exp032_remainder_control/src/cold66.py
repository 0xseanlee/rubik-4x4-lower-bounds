# Operator norm of the high part K_high = (1-P_A)K(1-P_B) (functions of <= k pieces removed) restricted to cold placements C_A x C_B (coldest share of the placements of each cluster by r_A, r_B).
# If h_A, h_B vanish outside C_A, C_B:  |E_w[h_A h_B] - (terms with <= k pieces on one side)| <= |1_{C_A} K_high 1_{C_B}| * |h_A| * |h_B|.
import numpy as np, sys, itertools
from scipy.sparse.linalg import svds, LinearOperator
f,note=sys.argv[1],sys.argv[2]
a=np.fromfile(f,dtype=np.float32).reshape(13824,13824); ia=np.where(a.max(1)>0)[0]; ib=np.where(a.max(0)>0)[0]; a=a[np.ix_(ia,ib)]; adm=a>0; n=int(adm.sum()); tot=a.sum(dtype=np.float64)
rA=a.sum(1,dtype=np.float64)/tot*len(ia); rB=a.sum(0,dtype=np.float64)/tot*len(ib); sA=np.sqrt(rA).astype(np.float32); sB=np.sqrt(rB).astype(np.float32)
O=np.outer(sA,sB); D=np.where(adm,(a*np.float32(n/tot))/O-O,0)*np.float32(np.sqrt(len(ia)*len(ib))/n); del a,O,adm
def basis(idx,w,k):
    d=[(idx//24**(2-j))%24 for j in range(3)]; cols=[]
    for T in itertools.combinations(range(3),k):
        key=np.zeros(len(idx),int)
        for j in T: key=key*24+d[j]
        for v in np.unique(key): cols.append((key==v)*w)
    M=np.array(cols,dtype=np.float64).T; G=M.T@M; e,V=np.linalg.eigh(G); ok=e>1e-9*e[-1]; return (M@(V[:,ok]/np.sqrt(e[ok]))).astype(np.float32)
def top(M,k=2):
    L=LinearOperator(M.shape,matvec=lambda y:M@y.ravel().astype(np.float32),rmatvec=lambda x:M.T@x.ravel().astype(np.float32),dtype=np.float32)
    return np.sort(svds(L,k=k,return_singular_vectors=False,tol=1e-4,ncv=16,random_state=1))[::-1]
print(note,flush=True)
for k in (1,2):
    UA,UB=basis(ia,sA,k),basis(ib,sB,k); M=D-UA@(UA.T@D); M=M-(M@UB)@UB.T
    for q in (1.0,0.9,0.5,0.1):
        A=rA<=np.quantile(rA,q); B=rB<=np.quantile(rB,q); S=M[np.ix_(A,B)]; t=top(S); print('   <= %d pieces removed, coldest %4.0f %% of each side (%d x %d): norm %.6f, second %.6f, HS %.5f, largest entry x sqrt(sizes) %.2f'%(k,100*q,A.sum(),B.sum(),t[0],t[1],np.linalg.norm(S),np.abs(S).max()*np.sqrt(len(ia)*len(ib))),flush=True)
    del M
