import numpy as np
from modelB import *
D=30; Z=np.load('pairsBTM_D30.npz'); tot=Z['WC'].sum(1)[0]
face=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
n=24; J=np.eye(n)-np.ones((n,n))/n
Pc=np.array([[ (face[i]==face[j])/4 for j in range(n)] for i in range(n)])  # colour averaging
def rep(name,sv,d,k=12):
    s=np.sqrt(d)*sv; print('%-28s d=%d  total s=%.4f  top s_i: %s'%(name,d,np.sqrt((s**2).sum()),np.array2string(s[:k],precision=4,max_line_width=200)))
# 1-body
def one(M,name,left=None):
    A=J@(M)@J
    if left is not None: A=left@A
    rep(name,np.linalg.svd(A)[1],23)
W1=Z['WC'].reshape(24,24,24,24)[:,0].sum(2)/tot; C1=Z['WC'].reshape(24,24,24,24)[0].sum(1)/tot
one(W1,'W1'); one(C1,'C1 col',Pc)
JJ=np.kron(J,J)
A=JJ@(Z['WC']/tot)@JJ; A=np.kron(np.eye(24),Pc)@A
U,s,V=np.linalg.svd(A); rep('W x C(colour)',s,529)
np.savez('modeB_WC.npz',U=U[:,:20],V=V[:20],s=s[:20])
# CC and WW: symmetric [22,2] and antisymmetric [22,1,1]
def two(F,name,colour=False):
    F=F/tot; idx=[(i,j) for i in range(24) for j in range(24) if i!=j]; ii=[i*24+j for i,j in idx]
    F=F[np.ix_(ii,ii)]
    if colour:
        # average start over colour stabiliser S4^6
        key=[(face[i],face[j]) for i,j in idx]; keys={k:a for a,k in enumerate(sorted(set(key)))}
        P=np.zeros((552,552)); lab=np.array([keys[k] for k in key])
        for a in range(len(keys)):
            m=lab==a; P[np.ix_(m,m)]=1/m.sum()
        F=P@F
    # projector off 1-body: span of e_i(first), e_j(second)
    B=np.zeros((552,48)); 
    for r,(i,j) in enumerate(idx): B[r,i]=1; B[r,24+j]=1
    Q,_,_=np.linalg.svd(B,full_matrices=False); Q=Q[:,:47]; H=np.eye(552)-Q@Q.T
    swap=np.zeros((552,552)); pos={p:r for r,p in enumerate(idx)}
    for r,(i,j) in enumerate(idx): swap[r,pos[j,i]]=1
    S=(np.eye(552)+swap)/2; T=(np.eye(552)-swap)/2
    for P,d,t in((S,252,'sym [22,2]'),(T,253,'alt [22,1,1]')):
        X=P@H@F@H@P; U,s,V=np.linalg.svd(X); rep(name+' '+t,s,d); np.savez('modeB_%s_%s.npz'%(name,t[:3]),U=U[:,:20],V=V[:20],s=s[:20])
two(Z['WW'],'WW'); two(Z['CC'],'CC col',True)
# W x K : corner stickers (excluding DBL cubie) 21-dim; reps of corner group: perm part (std of S7,6 dims) and oriented part (14)
F=(Z['WK']/tot); free=[i for i,s in enumerate(Kst) if s[0]!=(0,0,0)]
ix=[i*24+j for i in range(24) for j in free]; F=F[np.ix_(ix,ix)]
Pcub=np.array([[ (Kst[a][0]==Kst[b][0])/3 for b in free] for a in free]); J21=np.eye(21)-np.ones((21,21))/21
for P,d,t in((Pcub-np.ones((21,21))/21,23*6,'W x cubieperm'),(np.eye(21)-Pcub,23*14,'W x oriented')):
    X=np.kron(J,P)@F@np.kron(J,P); s=np.linalg.svd(X)[1]; rep(t,s,d)
