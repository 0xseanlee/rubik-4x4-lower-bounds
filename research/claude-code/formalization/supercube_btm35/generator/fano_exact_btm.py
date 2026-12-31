# Exact (big-int) SSTM d<=32 DP on the Fano quotient Q = Fin30 x Fin729, mirroring the Lean
# definitions dpEnd/dpAvail/dpTotal with invStepQ, in the Lean model's corner conventions.
import itertools, json, sys
from math import factorial
GP=[[0,1,2,5,3,6,4],[0,2,6,3,4,1,5],[4,1,0,3,6,5,2]]
GO=[[0,0,0,0,0,0,0],[0,2,1,0,0,1,2],[1,0,2,0,2,0,1]]
BC={1:[9,3,3,3],2:[6,12,13,12],3:[0,1,0,1]}   # BTM per-axis block counts by (cost, outer-layer turn)
TRI=[(a,b,c) for a in range(7) for b in range(a+1,7) for c in range(b+1,7)]
TIDX={t:i for i,t in enumerate(TRI)}
L0=[(0,1,3),(1,2,4),(2,3,5),(3,4,6),(4,5,0),(5,6,1),(6,0,2)]
perms=list(itertools.permutations(range(7)))
planes=[]
for r in perms:
    m=0
    for l in L0: m|=1<<TIDX[tuple(sorted(r[x] for x in l))]
    if m not in planes: planes.append(m)
F=planes[int(sys.argv[1]) if len(sys.argv)>1 else 6]
lines=[TRI[i] for i in range(35) if F>>i&1]
isline=lambda x,y,z: tuple(sorted((x,y,z))) in lines
def lineset(s): return tuple(isline(s[a],s[b],s[c]) for (a,b,c) in TRI)
cos=[]; cid={}
for s in perms:
    L=lineset(s)
    if L not in cos: cos.append(L)
    cid[s]=cos.index(L)
assert len(cos)==30 and cid[tuple(range(7))]==0
rep=[next(s for s in perms if cid[s]==k) for k in range(30)]
fstep=[[cid[tuple(rep[k][GP[a][c]] for c in range(7))] for k in range(30)] for a in range(3)]
finv=[[fstep[a].index(k) for k in range(30)] for a in range(3)]
# check well-definedness on all perms
for s in perms:
    for a in range(3): assert cid[tuple(s[GP[a][c]] for c in range(7))]==fstep[a][cid[s]]
def enc(d): x=0
def enc(d):
    x=0
    for i in range(6): x=x*3+d[i]
    return x
def dec(x):
    d=[0]*7
    for i in range(5,-1,-1): d[i]=x%3; x//=3
    d[6]=(-sum(d[:6]))%3; return d
neg=lambda v:(-v)%3
# Lean: proj twist = encodeTw(negMod3 o cOri). stepTw5103 a t = encodeTw(c -> (decodeTw t (genCPos a c) + 3 - genCOri a c) % 3)
def stepTw(a,t):
    d=dec(t); return enc([(d[GP[a][c]]-GO[a][c])%3 for c in range(7)])
tstep=[[stepTw(a,t) for t in range(729)] for a in range(3)]
tinv=[[0]*729 for a in range(3)]
for a in range(3):
    for t in range(729): tinv[a][tstep[a][t]]=t
N=30*729; q0=0  # (k=0,t=0) -> index k*729+t
def invQ(a,q): return finv[a][q//729]*729+tinv[a][q%729]
IQ=[[invQ(a,q) for q in range(N)] for a in range(3)]
d=34
End={}  # (m,a) -> list
def avail(m,a):
    if m==0: return [1 if q==q0 else 0 for q in range(N)]
    o=[b for b in range(3) if b!=a]; e1,e2=End[(m,o[0])],End[(m,o[1])]
    return [e1[q]+e2[q] for q in range(N)]
tot=[1 if q==q0 else 0 for q in range(N)]
AV={}
for m in range(1,d+1):
    for a in range(3):
        res=[0]*N
        for c in (1,2,3):
            if c>m: continue
            if (m-c,a) not in AV: AV[(m-c,a)]=avail(m-c,a)
            av=AV[(m-c,a)]
            for k in range(4):
                bc=BC[c][k]
                if bc==0: continue
                # q -> invStep^k q
                for q in range(N):
                    x=q
                    for _ in range(k): x=IQ[a][x]
                    res[q]+=bc*av[x]
        End[(m,a)]=res
    for a in range(3):
        e=End[(m,a)]
        for q in range(N): tot[q]+=e[q]
    for key in [kk for kk in AV if kk[0]<m-3]: del AV[key]
A=factorial(24)//2; POP=168*(2*A*A)          # supercube: labelled positions per class of 168 corner states
Wall=min(tot); qall=tot.index(Wall)
cand=[(tot[k*729],k) for k in range(30)]        # classes with twist 0 (the generator needs t = 0)
W,kS=min(cand); qs=kS*729
print("total",sum(tot)); print("global min class",qall//729,qall%729,"count",Wall,"ratio",Wall/POP)
print("twist-0 min class",kS,0,"count",W,"ratio",W/POP,"certifies",W<POP)
print("twist-0 classes below population:",sum(1 for c,k in cand if c<POP),"of 30")
json.dump({"lines":lines,"cosets":[[int(b) for b in L] for L in cos],"fstep":fstep,"finv":finv,"target":[kS,0],"W":str(W),"total":str(sum(tot)),"reps":rep,"tri":TRI},open("fano_data.json","w"))
