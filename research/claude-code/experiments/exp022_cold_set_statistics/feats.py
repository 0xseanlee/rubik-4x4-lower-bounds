# export top singular features of the pair-level word operator at budget D: xi(x)=sqrt(d) <u, rho(x) v>
import numpy as np, sys
from model import *
D=int(sys.argv[1]) if len(sys.argv)>1 else 35
Z=np.load('pairs_D%d.npz'%D); tot=Z['WC'].sum(1)[0]
face=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
n=24; J=np.eye(n)-np.ones((n,n))/n
Pc=np.array([[ (face[i]==face[j])/4 for j in range(n)] for i in range(n)])
feats=[] # (name,type,u(24x24),v(24x24),s)
def add(name,ty,X,d,k):
    U,s,V=np.linalg.svd(X)
    for i in range(k):
        feats.append((name+str(i),ty,(np.sqrt(d)*U[:,i]).reshape(24,24),V[i].reshape(24,24),np.sqrt(d)*s[i]))
JJ=np.kron(J,J)
add('WC','WC',np.kron(np.eye(24),Pc)@JJ@(Z['WC']/tot)@JJ,529,2)
def two(F,colour):
    F=F/tot; idx=[(i,j) for i in range(24) for j in range(24) if i!=j]; ii=np.array([i*24+j for i,j in idx]); F=F[np.ix_(ii,ii)]
    if colour:
        key=np.array([face[i]*6+face[j] for i,j in idx]); P=np.zeros((552,552))
        for a in set(key): m=key==a; P[np.ix_(m,m)]=1/m.sum()
        F=P@F
    B=np.zeros((552,48))
    for r,(i,j) in enumerate(idx): B[r,i]=1; B[r,24+j]=1
    Q=np.linalg.svd(B,full_matrices=False)[0][:,:47]; H=np.eye(552)-Q@Q.T
    pos={p:r for r,p in enumerate(idx)}; sw=np.zeros((552,552))
    for r,(i,j) in enumerate(idx): sw[r,pos[j,i]]=1
    S=(np.eye(552)+sw)/2; X=S@H@F@H@S; Y=np.zeros((576,576)); Y[np.ix_(ii,ii)]=X; return Y
add('WW','WW',two(Z['WW'],False),252,1)
add('CC','CC',two(Z['CC'],True),252,2)
free=np.array([s[0]!=(0,0,0) for s in Kst]); Pcub=np.array([[ (Kst[a][0]==Kst[b][0])/3*free[a]*free[b] for b in range(24)] for a in range(24)])
O=np.outer(free,free)/21
F=Z['WK']/tot
add('WKo','WK',np.kron(J,np.diag(free*1.)-Pcub)@F@np.kron(J,np.diag(free*1.)-Pcub),322,2)
add('WKp','WK',np.kron(J,Pcub-O)@F@np.kron(J,Pcub-O),138,1)
W1=J@(Z['WC'].reshape(24,24,24,24)[:,0].sum(2)/tot)@J
add('W1','WK',np.kron(W1,O),23,3)
ty={'WW':0,'WC':1,'CC':2,'WK':3}
with open('feats_D%d.bin'%D,'wb') as f:
    np.array([len(feats)],dtype=np.int32).tofile(f)
    for nm,t,u,v,s in feats: np.array([ty[t]],dtype=np.int32).tofile(f); u.astype(np.float64).tofile(f); v.astype(np.float64).tofile(f)
np.save('feats_s.npy',np.array([f[4] for f in feats])); print([(f[0],round(f[4],4)) for f in feats])
# perms: kinds x axis x layer(1..3)
with open('perms.bin','wb') as f:
    for k in 'WCK':
        pm=perms(k)
        for a in range(3):
            for l in (1,2,3): pm[a,l].astype(np.int32).tofile(f)
