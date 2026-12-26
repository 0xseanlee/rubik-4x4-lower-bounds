# classify pair relations (piece i home, piece j home ; end slots s,t) into O_h-orbits: relation = (orbit of (i,j) under rotations+reflections jointly with (s,t))
# invariants used: joint orbit under end-rotations (24) and simultaneous start/end symmetries -> count features via orbit ids of the START pair type and END pair type
import numpy as np
from model import *
pW,pC,pK=perms('W'),perms('C'),perms('K')
face=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
gens=[]
for a in range(3):
    x=[np.arange(24) for _ in range(3)]
    for l in range(4): x=[pW[a,l][x[0]],pC[a,l][x[1]],pK[a,l][x[2]]]
    gens.append(x)
def refl(p): return (3-p[0],p[1],p[2])
rW=np.array([iW[refl(p)] for p in W]); rC=np.array([iC[refl(p)] for p in C]); rK=np.array([iK[(refl(s[0]),(s[1][0],-s[1][1] if s[1][0]==0 else s[1][1]))] for s in Kst])
gens.append([rW,rC,rK])
def orb(k1,k2):
    ix={'W':0,'C':1,'K':2}; lab=-np.ones(576,int); n=0
    for z in range(576):
        if lab[z]>=0: continue
        st=[z]; lab[z]=n
        while st:
            q=st.pop(); i,j=divmod(q,24)
            for g in gens:
                r=g[ix[k1]][i]*24+g[ix[k2]][j]
                if lab[r]<0: lab[r]=n; st.append(r)
        n+=1
    return lab.reshape(24,24),n
if __name__=="__main__":
    for k in ('WW','WC','CC','WK'): print(k,orb(*k)[1])
