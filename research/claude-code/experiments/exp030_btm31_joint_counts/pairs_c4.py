# Summaries of the conditional pair tables at the coldest corner state q*: wing pairs (from ctab) and centre-colour 4-sets (from ctab2).
import numpy as np, sys
ct, c4 = sys.argv[1], sys.argv[2]
f=open(c4,'rb'); N=np.fromfile(f,np.int64,1)[0]; H=np.fromfile(f,np.int64,6*10626).reshape(6,10626)
r=H/N*10626; e=np.sqrt(10626/N)
print('centre colour 4-sets at q*: N=%d, noise sd per class %.4f'%(N,e))
for c in range(6): print(' colour %d: min %.4f max %.4f  sd %.4f (noise %.4f)'%(c,r[c].min(),r[c].max(),r[c].std(),e))
f=open(ct,'rb'); st,M=np.fromfile(f,np.int64,2); W1=np.fromfile(f,np.int64,576).reshape(24,24)/M; C1=np.fromfile(f,np.int64,144); WW=np.fromfile(f,np.int64,24**4).reshape(24,24,24,24)/M
best=(9,None); prodbest=9; m=~np.eye(24,dtype=bool)
for i in range(24):
  for j in range(i+1,24):
    J=WW[i,:,j,:]*552; v=J[m].min()
    if v<best[0]: best=(v,(i,j))
    prodbest=min(prodbest,np.outer(W1[i]*24,W1[j]*24)[m].min())
print('wing pairs at q*: min joint density %.4f at %s (noise sd %.4f); min product of singles %.4f; single min %.4f'%(best[0],best[1],np.sqrt(552/M),prodbest,(W1*24).min()))
