import numpy as np, sys
f=open(sys.argv[1],'rb'); st,N=np.fromfile(f,np.int64,2); rd=lambda *s: np.fromfile(f,np.int64,int(np.prod(s))).reshape(s)
W1=rd(24,24)/N; C1=rd(6,24)/N; WW=rd(24,24,24,24)/N; WC=rd(24,24,6,24)/N; CC=rd(6,24,6,24)/N
u=W1*24-1; print('state',st,'N',N); print('wing singles: chi2 total %.4f (noise %.4f), min/max density %.3f %.3f'%((u**2).sum()/24, 24*23/N, (u+1).min(),(u+1).max()))
c=C1*6-1; print('centre colour singles: min/max density %.3f %.3f, rms %.4f'%((c+1).min(),(c+1).max(), np.sqrt((c**2).mean())))
# log density tilt from singles only
l=np.log(W1*24); print('sum over wings of min log density %.3f'%l.min(1).sum())
from scipy.optimize import linear_sum_assignment as L
r,k=L(l); print('best wing permutation by singles: log ratio %.3f'%l[r,k].sum())
lc=np.log(C1*6); lcp=np.repeat(lc,4,0); r,k=L(lcp); print('best centre colouring by singles: log ratio %.3f'%lcp[r,k].sum())
def cl(a): return a
# pair residual chi2
iu=[(i,j) for i in range(24) for j in range(i+1,24)]
x=0; 
for i,j in iu:
    P=WW[i,:,j,:]*552; Q=np.outer(W1[i],W1[j])*576; m=~np.eye(24,dtype=bool); x+=((P-Q)[m]**2).sum()/552
print('wing-wing pair residual chi2 %.4f (noise %.4f)'%(x, 276*552/N))
y=0
for i in range(24):
    for c0 in range(6):
        P=WC[i,:,c0,:]*24*6; Q=np.outer(W1[i],C1[c0])*24*6; y+=((P-Q)**2).sum()/576/6
print('wing-centre residual (colour cells) %.4f (noise %.4f)'%(y,24*6*576/6*1.0*5/6*6/N))
