# Dependence between two three-piece clusters A, B from an exact six-piece density r_AB (lab6.cpp), beyond functions of at most k pieces on both sides.
# Form: DD(phi,psi) = E_u[(r_AB - r_A r_B) phi psi], u = uniform law on ADMISSIBLE placements of A u B, so slot exclusion alone gives 0.  Norm = sup DD/(|phi| |psi|), norms in L2 of the word law of A and of B.
# Functions of <= k pieces are projected out in L2 of the word law of A (of B).  Last block: tilts h = r^-beta, relative error of  E_u[(r_A h_A)(r_B h_B)]  as an approximation of E_w[h_A h_B], and its part beyond k pieces with the bound rho_k*|h_A|*|h_B|.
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
def top(M,k=3):
    L=LinearOperator(M.shape,matvec=lambda y:M@y.ravel().astype(np.float32),rmatvec=lambda x:M.T@x.ravel().astype(np.float32),dtype=np.float32)
    return np.sort(svds(L,k=k,return_singular_vectors=False,tol=1e-4,ncv=16,random_state=1))[::-1]
print(note,'| %d x %d placements, admissible pairs %d'%(len(ia),len(ib),n),flush=True)
print('   all functions                    norm %s HS %.5f'%(np.round(top(D),6),np.linalg.norm(D)),flush=True); keep={}
for k in (1,2):
    UA,UB=basis(ia,sA,k),basis(ib,sB,k); M=D-UA@(UA.T@D); M=M-(M@UB)@UB.T; t=top(M); keep[k]=(UA,UB,t[0])
    print('   functions of <= %d pieces removed norm %s HS %.5f   (dimensions removed %d, %d)'%(k,np.round(t,6),np.linalg.norm(M),UA.shape[1],UB.shape[1]),flush=True); del M
for b in (8,32,64):
    lA=-b*np.log(rA); lB=-b*np.log(rB); hA=np.exp(lA-lA.max()); hB=np.exp(lB-lB.max()); EA=(rA*hA).mean(); EB=(rB*hB).mean(); x=(np.sqrt(rA)*hA/np.sqrt(len(ia))/EA).astype(np.float32); y=(np.sqrt(rB)*hB/np.sqrt(len(ib))/EB).astype(np.float32)
    s='   beta %3d: norms %.3f %.3f, relative error %+.2e'%(b,np.linalg.norm(x),np.linalg.norm(y),float(x.astype(float)@(D@y)))
    for k in (1,2):
        UA,UB,t=keep[k]; x2=x-UA@(UA.T@x); y2=y-UB@(UB.T@y); s+=' | beyond %d: %+.2e, bound %.2e'%(k,float(x2.astype(float)@(D@y2)),t*np.linalg.norm(x2)*np.linalg.norm(y2))
    print(s,flush=True)
