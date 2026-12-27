# exact pair channels at D=35 (OBTM): P_words(adjacent pair preserved), uniform value, and the "never separated" survivor mass
import numpy as np
from model import *
D=35
Z=np.load('../p7/pairs_D35.npz'); tot=Z['WC'].sum(1)[0]; print('words/N check', tot)
W_=np.array(W); C_=np.array(C)
face=lambda p:[(i,p[i]) for i in range(3) if p[i] in(0,3)]
adj=lambda p,q: sum(abs(a-b) for a,b in zip(p,q))==1
WWp=[(i,j) for i in range(24) for j in range(24) if i<j and adj(W[i],W[j])]
WCp=[(i,j) for i in range(24) for j in range(24) if adj(W[i],C[j])]
CCp=[(i,j) for i in range(24) for j in range(24) if i<j and adj(C[i],C[j])]
KWp=[]  # corner sticker flag: corner cubie + edge direction axis d ; use sticker with axis = edge direction
for i,p in enumerate(W):
    d=[a for a in range(3) if p[a] in(1,2)][0]; q=list(p); q[d]=0 if p[d]==1 else 3; q=tuple(q)
    s=(q,(d,1 if q[d]==3 else -1)); KWp.append((i,iK[s]))
print(len(WWp),len(WCp),len(CCp),len(KWp))
R=lambda k:(Z[k]/tot).reshape(24,24,24,24)
def pres(k,pairs,sym=False):
    M=R(k); out=[]
    P=set(pairs)|({(b,a) for a,b in pairs} if sym else set())
    for i,j in pairs: out.append(sum(M[i,j,a,b] for a,b in P))
    return np.array(out)
# labelled adjacency preserved: pair lands on an adjacent pair of slots of the same type (with matching geometry)
cw=pres('WK',KWp); ww=pres('WW',WWp,True); print('CW labelled preserved per pair %.6f uniform %.6f  excess total %.5f'%(cw.mean(),1/24*24/24, (cw-1/24).sum()))
print('WW partner preserved %.6f uniform %.6f excess total %.5f'%(ww.mean(),1/23,(ww-1/23).sum()))
# wing-centre: wing i facelet on face f of centre j. geometry: wing slot u has two adjacent centres; type +/-: rotation class
rots=[]
def rotmap(a):
    P=np.arange(24);Q=np.arange(24);S=np.arange(24)
    pw_,pc_,pk_=perms('W'),perms('C'),perms('K')
    for l in range(4): P=pw_[a,l][P];Q=pc_[a,l][Q];S=pk_[a,l][S]
    return P,Q,S
gen=[rotmap(a) for a in range(3)]; G=[(np.arange(24),)*3]; seen={tuple(G[0][0])}
for g in G:
    for h in gen:
        n=tuple(h[k][g[k]] for k in range(3))
        if tuple(n[0]) not in seen: seen.add(tuple(n[0])); G.append(n)
print('rotations',len(G))
orb=[];S=set(WCp)
while S:
    i,j=min(S); o={(g[0][i],g[1][j]) for g in G}; S-=o; orb.append(sorted(o))
print('WC orbits',[len(o) for o in orb])
fidx=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
M=R('WC'); 
for o in orb:
    lab=np.array([sum(M[i,j,a,b] for a,b in o) for i,j in o])
    col=np.array([sum(M[i,jj,a,b] for a,b in o for jj in range(24) if fidx[jj]==fidx[j]) for i,j in o])
    print('WC type: labelled preserved %.6f (u %.6f) excess total %.5f | colour match %.6f (u %.6f) excess total %.5f'%(lab.mean(),1/24,(lab-1/24).sum(),col.mean(),1/6,(col-1/6).sum()))
M=R('CC'); P=set(CCp)|{(b,a) for a,b in CCp}
so=[];S=set(P)
while S:
    i,j=min(S); o={(g[1][i],g[1][j]) for g in G}; S-=o; so.append(sorted(o))
print('CC ordered orbits',[len(o) for o in so])
lab=np.array([sum(M[i,j,a,b] for a,b in P) for i,j in CCp]); 
print('CC labelled adjacency preserved %.6f (u %.6f) excess total %.5f'%(lab.mean(),len(P)/(24*23),(lab-len(P)/552).sum()))
# expected number of adjacent same-colour slots pairs
same=[(i,j) for i in range(24) for j in range(24) if i!=j and fidx[i]==fidx[j]]
e=sum(M[i,j,a,b] for i,j in same for a,b in CCp); print('E[# same-colour adjacent slot pairs] words %.5f uniform %.5f excess %.5f'%(e, 24*3/23., e-24*3/23.))
