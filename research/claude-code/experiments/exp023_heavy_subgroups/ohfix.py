# number of 4x4x4 positions fixed by all 48 cube symmetries (conjugation): pieces as rigid objects, labelled wings/corners, centre colours
import itertools, numpy as np
from model import W,C,K
sym=[(p,s) for p in itertools.permutations(range(3)) for s in itertools.product((0,1),repeat=3)]
def act(g,x): p,s=g; return tuple((3-x[p[i]]) if s[i] else x[p[i]] for i in range(3))
def dact(g,d): # facelet direction (axis,side 0/3)
    p,s=g; i=p.index(d[0]); return (i,3-d[1] if s[i] else d[1])
# wings: equivariant maps w0 -> w1 extend uniquely iff Stab(w0) fixes w1; each wing cubie has one orientation per slot (chirality) so cubie maps suffice
w0=W[0]; nW=[w1 for w1 in W if all(act(g,w1)==w1 for g in sym if act(g,w0)==w0)]
c0=C[0]; F=[(a,s) for a in range(3) for s in (0,3)]; nC=[f for f in F if all(dact(g,f)==f for g in sym if act(g,c0)==c0)]
def balanced(f): return True
# corners: (cubie, facelet) stickers; equivariant sticker maps that are rigid (orientation preserving on each corner)
Ks=[(p,(a,p[a])) for p in K for a in range(3)]; k0=Ks[0]
nK=[]
for k1 in Ks:
    if not all((act(g,k1[0]),dact(g,k1[1]))==k1 for g in sym if (act(g,k0[0]),dact(g,k0[1]))==k0): continue
    m={(act(g,k0[0]),dact(g,k0[1])):(act(g,k1[0]),dact(g,k1[1])) for g in sym}
    ch=lambda p,axs:(1 if (axs[1]-axs[0])%3==1 else -1)*(-1)**sum(x==0 for x in p)     # handedness of the ordered facelet triple at corner p
    ok=all(len({m[(p,(a,p[a]))][0] for a in range(3)})==1 and ch(p,[0,1,2])==ch(m[(p,(0,p[0]))][0],[m[(p,(a,p[a]))][1][0] for a in range(3)]) for p in K)
    nK.append((k1,ok))
def parity(m): 
    seen=set(); s=0
    for x in m:
        l=0
        while x not in seen: seen.add(x); x=m[x]; l+=1
        s+=max(0,l-1)
    return s%2
print('wing maps',len(nW),'parities',[parity({act(g,w0):act(g,w1) for g in sym}) for w1 in nW],'| centre colourings',len(nC),'| corner sticker maps (rigid?)',nK)
print('|Fix(O_h)| =',len(nW)*len(nC)*sum(ok for _,ok in nK))
