# Correlation between two clusters under the common word, from exact joint densities (lab5 output, float32): A = wings, B = corners of one five-piece cluster.
import numpy as np, sys
from scipy.sparse.linalg import svds
def load(f,m): a=np.fromfile('../sem2/'+f,dtype=np.float32).astype(float); return a
L=[('../cp24/labx_w0_w1_w2_x0_x6_35.bin',3,2,'wings 0,1,2 | labelled centre slots 0,6'),('../cp24/labx_w0_w2_w1_w4_x0_35.bin',4,1,'wings 0,2,1,4 | labelled centre slot 0')] if len(sys.argv)>1 else [('lab_w2_w5_w3_k0_k2_35.bin',3,2,'wings 2,5,3 | corners 0,2'),('lab_w6_w8_w4_w2_k1_35.bin',4,1,'wings 6,8,4,2 | corner 1'),('lab_w12_w18_w8_k3_35.bin',3,1,'wings 12,18,8 | corner 3')]
for f,na,nb,note in L:
    a=load(f,na+nb).reshape(24**na,24**nb); ia=np.where(a.sum(1)>0)[0]; ib=np.where(a.sum(0)>0)[0]; a=a[ia][:,ib]; a=a/a.mean(); rA=a.mean(1); rB=a.mean(0)
    K=a/np.sqrt(rA[:,None]*rB[None,:])-np.sqrt(rA[:,None]*rB[None,:]); K/=np.sqrt(a.size); hs=np.linalg.norm(K); G=K.T@K; ev=np.sqrt(np.maximum(np.linalg.eigvalsh(G),0))[::-1][:4]
    print('%s: |Q_A| x |Q_B| = %d x %d ; min r_A %.4f, min r_B %.4f, min r_AB %.4f, home %.3f vs %.3f*%.3f'%(note,len(ia),len(ib),rA.min(),rB.min(),a.min(),a.max(),rA.max(),rB.max()))
    print('   connected part: Hilbert-Schmidt norm %.4f, largest maximal correlations %s ; min and max of r_AB/(r_A r_B): %.4f %.4f'%(hs,np.round(ev,5),(a/(rA[:,None]*rB[None,:])).min(),(a/(rA[:,None]*rB[None,:])).max()))
    for b in (8,32,128):
        hA=rA**-b; hB=rB**-b; hA/=hA.mean(); hB/=hB.mean(); EA=(rA*hA).mean(); EB=(rB*hB).mean(); E=(a*(hA[:,None]*hB[None,:])).mean(); print('   beta %3d: E_w h_A = %.5f, E_w h_B = %.5f, E_w[h_A h_B]/(E_w h_A E_w h_B) - 1 = %+.2e ; trivial Cauchy-Schwarz bound %.2e'%(b,EA,EB,E/(EA*EB)-1,np.sqrt(((rA*hA**2).mean()/EA**2-1)*((rB*hB**2).mean()/EB**2-1))))
