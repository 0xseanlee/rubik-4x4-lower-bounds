# Pair-level estimate of the density of the words (cost <= 35) on the centrally symmetric positions T.
# ln r(q) ~ sum of one-piece and pair terms (tables energy_D35.bin); mean of exp over uniform q in T against uniform positions.
# usage: python3 inv_pairdens.py energy_D35.bin [seed] [samples]     (energy_D35.bin: written by exp022_cold_set_statistics/energy.py)
import numpy as np, sys, os
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../exp022_cold_set_statistics'))
from model import W,C,K,Kst,iW,iC,iK
fl=open(sys.argv[1],'rb')
face=np.fromfile(fl,np.int32,24); K7=np.fromfile(fl,np.int32,7); stk=np.fromfile(fl,np.int32,48).reshape(24,2)
sh=dict(w=(24,24),c=(6,24),k=(7,24),ww=(24,24,24,24),wc=(24,6,24,24),cc=(6,6,24,24),wk=(24,7,24,24),ck=(6,7,24,24),kk=(7,7,24,24))
E={n:np.fromfile(fl,np.float64,int(np.prod(s))).reshape(s) for n,s in sh.items()}
assert fl.read()==b''
rng=np.random.default_rng(int(sys.argv[2]) if len(sys.argv)>2 else 1)
def mp(S,p): return tuple(int((3+S[i]*(2*p[i]-3))//2) for i in range(3))
STR={'inv':(-1,-1,-1),'mx':(-1,1,1),'my':(1,-1,1),'mz':(1,1,-1)}
def maps(S):
    w=np.array([iW[mp(S,p)] for p in W]); c=np.array([iC[mp(S,p)] for p in C])
    k=np.array([iK[(mp(S,p),(ax,sg*S[ax]))] for p,(ax,sg) in Kst])
    return w,c,k
M={n:maps(S) for n,S in STR.items()}
Iw,Ic,Ik=M['inv']; opp=np.array([1,0,3,2,5,4]); assert (face[Ic]==opp[face]).all()
cubs=sorted(set(p for p,_ in Kst)); cid={p:i for i,p in enumerate(cubs)}
stick=[[iK[(p,d)] for (q,d) in Kst if q==p] for p in cubs]
# proper cyclic order of the three stickers of a corner (chirality): order by axis, reversed on odd corners
def cyc(p):
    s=[iK[(p,(a,1 if p[a]==3 else -1))] for a in range(3)]
    sg=np.prod([1 if x==3 else -1 for x in p]); return s if sg==1 else [s[0],s[2],s[1]]
CY=[cyc(p) for p in cubs]
def place(q,a,b,t):           # piece at home corner a goes to corner b with twist t
    for i in range(3): q[CY[a][i]]=CY[b][(i+t)%3]
o=cid[(0,0,0)]
def sampleT(name):
    tw,tc,tk=M[name]
    q=np.full(24,-1); place(q,o,o,0)
    # opposite piece of o is forced
    a=cid[mp(STR['inv'],cubs[o])]
    for s in stick[o]: q[Ik[s]]=tk[q[s]]
    prs=[p for p in range(8) if p not in(o,a) and p<cid[mp(STR['inv'],cubs[p])]]
    used={o,cid[mp(STR[name],cubs[o])]}
    sl=[p for p in range(8) if p not in used and p<cid[mp(STR[name],cubs[p])]]
    for p,s in zip(prs,rng.permutation(sl)):
        if rng.integers(2): s=cid[mp(STR[name],cubs[s])]
        place(q,p,s,rng.integers(3))
        for x in stick[p]: q[Ik[x]]=tk[q[x]]
    assert sorted(q)==list(range(24))
    w=np.full(24,-1); pr=[i for i in range(24) if i<Iw[i]]; sr=[i for i in range(24) if i<tw[i]]
    for p,s in zip(pr,rng.permutation(sr)):
        if rng.integers(2): s=tw[s]
        w[p]=s; w[Iw[p]]=tw[s]
    c=np.full(24,-1); sr=[i for i in range(24) if i<tc[i]]
    col=rng.permutation(np.repeat([0,2,4],4))
    for s,k in zip(sr,col):
        k=k+rng.integers(2); c[s]=k; c[tc[s]]=opp[k]
    return w,c,q
def sampleU():
    q=np.full(24,-1); place(q,o,o,0); rest=[p for p in range(8) if p!=o]; tw=rng.integers(3,size=7); tw[6]=(-tw[:6].sum())%3
    for p,s,t in zip(rest,rng.permutation(rest),tw): place(q,p,s,t)
    return rng.permutation(24),rng.permutation(np.repeat(np.arange(6),4)),q
iu=np.triu_indices(24,1)
def L(w,c,q):
    k=q[K7]; fc=c[np.arange(24)]; s=np.arange(24); P=np.arange(24); m=np.arange(7)
    e1=E['w'][P,w].sum()+E['c'][fc,s].sum()+E['k'][m,k].sum()
    e2=E['ww'][iu[0],iu[1],w[iu[0]],w[iu[1]]].sum()+E['wc'][P[:,None],fc[None],w[:,None],s[None]].sum()
    e2+=E['cc'][fc[iu[0]],fc[iu[1]],iu[0],iu[1]].sum()+E['wk'][P[:,None],m[None],w[:,None],k[None]].sum()
    e2+=E['ck'][fc[:,None],m[None],s[:,None],k[None]].sum()
    a,b=np.triu_indices(7,1); e2+=E['kk'][a,b,k[a],k[b]].sum()
    return e1+e2
if __name__=='__main__':
    n=int(sys.argv[3]) if len(sys.argv)>3 else 4000
    def stat(v): v=np.array(v); e=np.exp(v); return 'mean L %+.4f  sd %.4f  mean exp L %.4f +- %.4f'%(v.mean(),v.std(),e.mean(),e.std()/np.sqrt(len(e)))
    print('uniform positions   ',stat([L(*sampleU()) for _ in range(n)]))
    allv=[]
    for name in STR:
        v=[L(*sampleT(name)) for _ in range(n)]; allv+=v; print('T, target %-4s      '%name,stat(v))
    print('T, all four targets ',stat(allv))
