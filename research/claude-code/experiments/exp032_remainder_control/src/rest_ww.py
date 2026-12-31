# wing | wing: clusters {a,b} | {c,d} (and 3|1) from the exact density of four wings; physical (exclusion) law, also for the uniform law
import numpy as np, itertools
a5=np.fromfile('../sem2/lab_w6_w8_w4_w2_k1_35.bin',dtype=np.float32).astype(float).reshape(24,24,24,24,24)
P=a5.sum(4); P/=P.sum(); names=['w6','w8','w4','w2']
U=(P>0).astype(float); U/=U.sum()
def basis(w,m,side):    # orthonormal basis of sqrt(P_side)*(one-piece functions); index = 24*i+j
    I,J=np.divmod(np.arange(576),24); cols=[(I==p)*w for p in range(24)]+[(J==p)*w for p in range(24)]
    M=np.array(cols).T; X,s,_=np.linalg.svd(M,full_matrices=False); return X[:,s>1e-9*s[0]]
def ana(P4,lab):
    M=P4.reshape(576,576); pa=M.sum(1); pb=M.sum(0); sa=np.sqrt(pa); sb=np.sqrt(pb); K=np.divide(M,np.outer(sa,sb),out=np.zeros_like(M),where=np.outer(sa,sb)>0)-np.outer(sa,sb)
    A=basis(sa,2,0); B=basis(sb,2,1); s=lambda X: np.linalg.svd(X,compute_uv=False)
    KA=K-A@(A.T@K); KK=KA-(KA@B)@B.T
    print('  %-28s full rho %.5f | one side restricted %.5f | (2,2) restricted: %s, HS %.5f'%(lab,s(K)[0],s(KA)[0],np.round(s(KK)[:4],5),np.linalg.norm(KK)))
for perm in [(0,1,2,3),(0,2,1,3),(0,3,1,2)]:
    lab=','.join(names[i] for i in perm[:2])+' | '+','.join(names[i] for i in perm[2:])
    ana(P.transpose(perm),lab+' words'); 
ana(U,'uniform law, any wings')
