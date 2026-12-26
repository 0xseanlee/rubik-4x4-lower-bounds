# Enumerate wide-only canonical words (anchored Rw/Uw/Fw, alternating axes) up to cost 6 on the 8 corner cubies
# (W acts rigidly on octants, so corner cubies determine the W-element). Find sigma-fixed elements by min length.
import itertools, numpy as np
def rot(axis,k):
    c,s=[(1,0),(0,1),(-1,0),(0,-1)][k%4]
    R=np.eye(3,dtype=int); i,j=[(1,2),(2,0),(0,1)][axis]
    R[i,i]=c;R[i,j]=-s;R[j,i]=s;R[j,j]=c
    return R
corners=list(itertools.product((-3,3),repeat=3))
ROT={(a,k):rot(a,k) for a in range(3) for k in (1,2,3)}
def key(st): return tuple(sorted((c,tuple(p),tuple(O.flatten())) for c,(p,O) in st.items()))
def apply(st,a,k):
    R=ROT[(a,k)]
    return {c:((R@p,R@O) if p[a]>0 else (p,O)) for c,(p,O) in st.items()}   # wide = layers with coord>0 (2 of 4)
P=np.array([[0,0,1],[1,0,0],[0,1,0]])   # sigma: (x,y,z)->(z,x,y), maps x-axis to y-axis, fixes (-3,-3,-3)
assert (P@np.array([1,0,0])==np.array([0,1,0])).all()
def sig(st):  # sigma g sigma^-1 on labeled cubies
    out={}
    for c,(p,O) in st.items():
        c2=tuple(P@np.array(c)); out[c2]=(P@p, P@O@P.T)
    return out
start={c:(np.array(c),np.eye(3,dtype=int)) for c in corners}
seen={key(start):0}; frontier=[(start,-1)]
fixed_by_len={}
for L in range(1,7):
    nf=[]
    for st,last in frontier:
        for a in range(3):
            if a==last: continue
            for k in (1,2,3):
                s2=apply(st,a,k); kk=key(s2)
                if kk in seen: continue
                seen[kk]=L; nf.append((s2,a))
                if key(sig(s2))==kk: fixed_by_len[L]=fixed_by_len.get(L,0)+1
    frontier=nf
    print("cost",L,"new elements",len(nf),"sigma-fixed new:",fixed_by_len.get(L,0),flush=True)
