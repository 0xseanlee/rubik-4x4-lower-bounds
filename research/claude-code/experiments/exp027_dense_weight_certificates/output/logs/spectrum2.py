# full two-body spectrum of the word average at D=35: singular values delta = sqrt(d) s in every isotypic two-body block
import numpy as np, sys
sys.path.insert(0,'/tmp/claude-0/s/801774154586/scratchpad/p7')
from model import *
Z=np.load('/tmp/claude-0/s/801774154586/scratchpad/p7/pairs_D35.npz'); print({k:Z[k].shape for k in Z.files})
tot=Z['WC'].sum(1)[0]; n=24; J=np.eye(n)-np.ones((n,n))/n
face=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C]); Pc=np.array([[(face[i]==face[j])/4 for j in range(n)] for i in range(n)])
free=np.array([s[0]!=(0,0,0) for s in Kst]); 
out={}
def rec(name,X,d,sym=1.0):
    s=np.linalg.svd(X,compute_uv=False)*np.sqrt(d); s=s[s>1e-9]; out[name]=s; print('%-10s modes %5d  sum delta^2 %.5f  top %s'%(name,len(s),(s**2).sum(),np.round(s[:10],4)))
JJ=np.kron(J,J)
rec('W1',J@(Z['WC'].reshape(n,n,n,n)[:,0].sum(2)/tot)@J,23)
rec('C1',Pc@J@(Z['WC'].reshape(n,n,n,n)[0].sum(1)/tot)@J if False else Pc@J@(Z['WC'].reshape(n,n,n,n).sum(0).sum(1)/24/tot)@J,23)
rec('WC',np.kron(np.eye(24),Pc)@JJ@(Z['WC']/tot)@JJ,529)
idx=[(i,j) for i in range(24) for j in range(24) if i!=j]; ii=np.array([i*24+j for i,j in idx]); pos={p:r for r,p in enumerate(idx)}
B=np.zeros((552,48))
for r,(i,j) in enumerate(idx): B[r,i]=1; B[r,24+j]=1
Q=np.linalg.svd(B,full_matrices=False)[0][:,:47]; H=np.eye(552)-Q@Q.T
sw=np.zeros((552,552)); 
for r,(i,j) in enumerate(idx): sw[r,pos[j,i]]=1
for nm,colour in (('WW',False),('CC',True)):
    F=(Z[nm]/tot)[np.ix_(ii,ii)]
    if colour:
        key=np.array([face[i]*6+face[j] for i,j in idx]); P=np.zeros((552,552))
        for a in set(key): m=key==a; P[np.ix_(m,m)]=1/m.sum()
        F=P@F
    for t,S,d in (('sym',(np.eye(552)+sw)/2,252),('alt',(np.eye(552)-sw)/2,253)): rec(nm+t,S@H@F@H@S,d)
