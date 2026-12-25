# Independent 4x4x4 cubie model: 64 cubies at coords in {-3,-1,1,3}^3, each with a 3x3 orientation matrix.
# Move = rotate every cubie whose coordinate along `axis` lies in `layers` by k quarter turns.
# Anchor DBL = (-3,-3,-3). Wide moves Rw/Uw/Fw = layers {1,3} on x/y/z.
import itertools
import numpy as np
def rot(axis,k):
    c,s=[(1,0),(0,1),(-1,0),(0,-1)][k%4]
    R=np.eye(3,dtype=int)
    i,j=[(1,2),(2,0),(0,1)][axis]
    R[i,i]=c;R[i,j]=-s;R[j,i]=s;R[j,j]=c
    return R
cubies=list(itertools.product((-3,-1,1,3),repeat=3))
def solved(): return {c:(np.array(c),np.eye(3,dtype=int)) for c in cubies}
def move(st,axis,layers,k):
    R=rot(axis,k); out={}
    for cid,(p,O) in st.items():
        if p[axis] in layers: out[cid]=(R@p,R@O)
        else: out[cid]=(p,O)
    return out
def is_id(st): return all((p==np.array(c)).all() and (O==np.eye(3,dtype=int)).all() for c,(p,O) in st.items())
WIDE={1,3}
for a,b in itertools.permutations(range(3),2):
    st=solved()
    for _ in range(3):
        st=move(st,a,WIDE,2); st=move(st,b,WIDE,2)
    # also confirm the shorter braid-form claim A2 B2 A2 = B2 A2 B2 and that A2 B2 != B2 A2
    s1=solved(); 
    for ax in (a,b,a): s1=move(s1,ax,WIDE,2)
    s2=solved()
    for ax in (b,a,b): s2=move(s2,ax,WIDE,2)
    same=all((s1[c][0]==s2[c][0]).all() and (s1[c][1]==s2[c][1]).all() for c in cubies)
    t1=move(move(solved(),a,WIDE,2),b,WIDE,2); t2=move(move(solved(),b,WIDE,2),a,WIDE,2)
    comm=all((t1[c][0]==t2[c][0]).all() and (t1[c][1]==t2[c][1]).all() for c in cubies)
    print("axes",a,b,": (A2B2)^3 == e:",is_id(st)," A2B2A2==B2A2B2:",same," A2B2==B2A2:",comm)
# sanity: a quarter wide turn is not the identity and the anchor never moves
st=move(solved(),0,WIDE,1); print("Rw != e:",not is_id(st)," anchor fixed:", (st[(-3,-3,-3)][0]==np.array((-3,-3,-3))).all())
