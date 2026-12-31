"""Independent check in the full 4x4x4 model (exp022 model.py: wings, centres, corner stickers): for every sigma-fixed corner state q there is an element x_q of the
block subgroup J (moves {2,3} on x,y,z) with corner state q, it is sigma-fixed on wings, centre pieces and corners, and its words are OBTM words of cost 1 per move."""
import sys; sys.path.insert(0,'..')
from model import *
sg=lambda p:(p[2],p[0],p[1]); sd=lambda d:((d[0]+1)%3,d[1])
S={'W':np.array([iW[sg(p)] for p in W]),'C':np.array([iC[sg(p)] for p in C]),'K':np.array([iK[(sg(s[0]),sd(s[1]))] for s in Kst])}
PM={k:perms(k) for k in 'WCK'}; assert cost((0,1,1))==1 and cost((0,2,2))==1 and cost((0,3,3))==1
mv=[]
for a in range(3):
    for e in (1,2,3): mv.append({k:pw(PM[k][a,3][PM[k][a,2]],e) for k in 'WCK'})
# sigma normalises the move set: sigma m(a,e) sigma^-1 = m(a+1,e)
for a in range(3):
    for e in range(3):
        for k in 'WCK': assert np.array_equal(S[k][mv[3*a+e][k][np.argsort(S[k])]],mv[3*((a+1)%3)+e][k])
# BFS over J on corners, carrying the full state by parent pointers; corner key = image of 7 reference stickers
ref=[i for i,s in enumerate(Kst) if s[1][0]==0 and s[0]!=(0,0,0)]
def key(P): 
    k=np.zeros(len(P),np.int64)
    for f in ref: k=(k<<5)|P[:,f].astype(np.int64)
    return k
U8=[{k:m[k].astype(np.uint8) for k in 'WCK'} for m in mv]
Kf=np.arange(24,dtype=np.uint8)[None,:]; Wf=Kf.copy(); Cf=Kf.copy(); seen=key(Kf); found=[]; lvl=0; total=0
while len(Kf):
    total+=len(Kf); fx=np.concatenate([(S['K'][x[:,np.argsort(S['K'])]]==x).all(1) for x in np.array_split(Kf,1+len(Kf)//200000)])
    fw=(S['W'][Wf[fx][:,np.argsort(S['W'])]]==Wf[fx]).all(1); fc=(S['C'][Cf[fx][:,np.argsort(S['C'])]]==Cf[fx]).all(1)
    assert fw.all() and fc.all(); found.append((lvl,int(fx.sum())))
    ka=np.concatenate([key(U8[t]['K'][Kf]) for t in range(9)]); k,u=np.unique(ka,return_index=True); del ka
    pos=np.searchsorted(seen,k); pos[pos==len(seen)]=0; new=seen[pos]!=k; u=u[new]; seen=np.sort(np.concatenate([seen,k[new]])); n0=len(Kf); t=u//n0; r=u%n0
    nk=[np.empty((len(u),24),np.uint8) for _ in range(3)]
    for m in range(9):
        z=t==m
        for q,(name,src) in enumerate((('K',Kf),('W',Wf),('C',Cf))): nk[q][z]=U8[m][name][src[r[z]]]
    Kf,Wf,Cf=nk; lvl+=1
print('J states',total,'; sigma-fixed corner states by J-depth (each has sigma-fixed wings and labelled centres):',found,'sum',sum(x[1] for x in found))
