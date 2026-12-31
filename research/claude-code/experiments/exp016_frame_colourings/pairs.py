import sys, numpy as np
from model import *
N=7401196841564901869874093974498574336000000000
D={'OBTM':35,'BTM':30,'SSTM':33,'SSQTM':38}
def run(metric,d,starts):
    # returns cumulative word distribution over ordered pair places, for each start pair; also number of words
    E=elems(metric); n=len(starts); mc=max(k for k,_ in E[0])
    d0=np.zeros((n,A,A)); 
    for i,(x,y) in enumerate(starts): d0[i,x,y]=1
    av=[[d0,d0,d0]]; tot=d0.copy(); cnt=[[1.,1.,1.]]; cw=1.
    for m in range(1,d+1):
        e=[];ce=[]
        for a in range(3):
            s=np.zeros_like(d0); c=0
            for k,p in E[a]:
                if k<=m:
                    inv=np.argsort(p); s+=av[m-k][a][:,inv][:,:,inv]; c+=cnt[m-k][a]
            e.append(s);ce.append(c)
        av.append([e[1]+e[2],e[0]+e[2],e[0]+e[1]]); cnt.append([ce[1]+ce[2],ce[0]+ce[2],ce[0]+ce[1]])
        if metric!='SSQTM' or m%2==1: 
            tot+=sum(e); cw+=sum(ce)
        if m>mc: av[m-mc-1]=None
    if metric=='SSQTM': tot-=d0; cw-=1
    return tot/cw,cw
if __name__=='__main__':
    for metric in sys.argv[1:]:
        d=D[metric] if metric!='SSQTM' else 37
        # pair classes modulo rotation; piece reps: corner piece -> its sticker 0,3,..; wings; centre places
        reps=list(range(0,24,3))+list(range(24,72))
        seen={}; orb=[]
        for x in reps:
            for y in reps:
                if x>=y: continue
                key=min(tuple(sorted((r[x]//3*3 if r[x]<24 else r[x], r[y]//3*3 if r[y]<24 else r[y]))) for r in rots)
                if key in seen: orb[seen[key]][1]+=1
                else: seen[key]=len(orb); orb.append([(x,y),1])
        st=[o[0] for o in orb]; P,cw=run(metric,d,st)
        half=2 if metric=='SSQTM' else 1
        R=cw*half/N
        # quotient by rotation of places: density relative to uniform on orbits
        typ=lambda x:'c' if x<24 else 'w' if x<48 else 'z'
        res={}
        lo={}
        for i,((x,y),m) in enumerate(orb):
            Q=sum(P[i][r][:,r] for r in rots)/24   # symmetrised distribution
            tx=[r for r in range(A) if typ(r)==typ(x)]; ty=[r for r in range(A) if typ(r)==typ(y)]
            sub=Q[np.ix_(tx,ty)]
            U=np.ones((24,24))
            if typ(x)==typ(y): 
                for u in range(24):
                    for v in range(24):
                        if (u//3==v//3 if typ(x)=='c' else u==v): U[u,v]=0
            U/=U.sum(); dens=np.where(U>0,sub/np.where(U>0,U,1),1)
            chi=((dens-1)**2*U).sum(); t=typ(x)+typ(y)
            res.setdefault(t,[0,0,9,0]); res[t][0]+=m*chi; res[t][1]+=m; res[t][2]=min(res[t][2],dens.min()); res[t][3]=max(res[t][3],dens.max())
        print(metric,'d',d,'R',round(R,5),'ln R',round(np.log(R),3),'sum',round(sum(v[0] for v in res.values()),4))
        for t,v in res.items(): print('   ',t,'pairs',v[1],'chi2 sum %.5f  min dens %.4f max %.4f'%(v[0],v[2],v[3]))
