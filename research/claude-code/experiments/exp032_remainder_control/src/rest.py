# Maximal correlation between two clusters after all functions that see only ONE piece of a cluster have been projected out on both sides.
# E_w[h_A h_B] - E_w h_A E_w h_B = <a, K b>, a = sqrt(r_A) h_A, b = sqrt(r_B) h_B. Terms with a one-piece function on one side are exact (cluster + one piece).
import numpy as np, itertools
def onebody(idx,n,w):   # orthonormal basis of sqrt(r) * (functions of one piece)
    cols=[]
    dig=[(idx//24**(n-1-k))%24 for k in range(n)]
    for k in range(n):
        for p in range(24):
            v=(dig[k]==p).astype(float)
            if v.any(): cols.append(v*w)
    M=np.array(cols).T; U,s,_=np.linalg.svd(M,full_matrices=False); return U[:,s>1e-9*s[0]]
for f,na,nb,note in [('../sem2/lab_w2_w5_w3_k0_k2_35.bin',3,2,'wings 2,5,3 | corners 0,2'),('labx_w0_w1_w2_x0_x6_35.bin',3,2,'wings 0,1,2 | labelled centre slots 0,6')]:
    a=np.fromfile(f,dtype=np.float32).astype(float).reshape(24**na,24**nb); ia=np.where(a.sum(1)>0)[0]; ib=np.where(a.sum(0)>0)[0]; a=a[ia][:,ib]; a/=a.mean(); rA=a.mean(1); rB=a.mean(0)
    K=(a/np.sqrt(rA[:,None]*rB[None,:])-np.sqrt(rA[:,None]*rB[None,:]))/np.sqrt(a.size)
    UA=onebody(ia,na,np.sqrt(rA)); UB=onebody(ib,nb,np.sqrt(rB))
    def top(M): return np.sqrt(np.maximum(np.linalg.eigvalsh(M.T@M),0))[::-1]
    s0=top(K); KA=K-UA@(UA.T@K); s1=top(KA); KB=K-(K@UB)@UB.T; s2=top(KB); KK=KA-(KA@UB)@UB.T; s3=top(KK)
    print(note,'| one-piece dimensions',UA.shape[1],UB.shape[1])
    print('  full K: HS %.4f top %s'%(np.linalg.norm(K),np.round(s0[:3],5)))
    print('  one-piece functions of A removed: HS %.4f top %s'%(np.linalg.norm(KA),np.round(s1[:3],5)))
    print('  one-piece functions of B removed: HS %.4f top %s'%(np.linalg.norm(KB),np.round(s2[:3],5)))
    print('  removed on both sides (>=2,>=2): HS %.4f top %s'%(np.linalg.norm(KK),np.round(s3[:3],5)))
    for b in (8,32,128):
        hA=rA**-b; hA/=hA.mean(); hB=rB**-b; hB/=hB.mean(); x=np.sqrt(rA/len(ia))*hA; y=np.sqrt(rB/len(ib))*hB; EA=(rA*hA).mean(); EB=(rB*hB).mean()
        x2=x-UA@(UA.T@x); y2=y-UB@(UB.T@y); tot=x@K@y/(EA*EB); rest=x2@KK@y2/(EA*EB)
        print('   beta %3d: relative error of the product %+.3e ; its (>=2,>=2) part %+.3e ; bound rho*|x2||y2| = %.2e (with full rho: %.2e)'%(b,tot,rest,s3[0]*np.linalg.norm(x2)*np.linalg.norm(y2)/(EA*EB),s0[0]*np.sqrt(max((rA*hA**2).mean()-EA**2,0)*max((rB*hB**2).mean()-EB**2,0))/(EA*EB)))
