import numpy as np
from indep import *
TP={k:np.array([turn(k,a,l,1) for a in range(3) for l in (1,2,3)]) for k in 'WCK'}; sv=np.load('feats_s.npy')
for t in 'wu':
    r=np.fromfile('r_%s.bin'%t).reshape(-1,74); Wp,Cp,Kf=(r[:,24*i:24*i+24].astype(int) for i in range(3)); s=slice(0,60000)
    L,g=score(Wp[s],Cp[s],Kf[s]); g=np.where(L<=-.75,g,0); assert (np.sort(Wp,1)==np.arange(24)).all() and (np.sort(Cp,1)==np.arange(24)).all() and (np.sort(Kf,1)==np.arange(24)).all() and (fullcorner(Kf[:,K7])==Kf).all()
    X=[]; n=len(Wp)
    for ty,u,w in F:
        A=Cp if ty==2 else Wp; B={0:Wp,1:Cp,2:Cp,3:Kf}[ty]; y=np.zeros(n)
        for j in range(24): y+=(w[A[:,j]][np.arange(n)[:,None],B]*u[j]).sum(1)
        X.append(y.mean())
    print(t,'rows',n,'max|dL| %.1e max|dg| %.1e'%(abs(L-r[s,72]).max(),abs(g-r[s,73]).max()),'feature means',np.round(X,4))
    # corner reachability: total twist in a facelet-cycle convention
    print('   distinct corner images of piece 0: ',np.bincount(Kf[:,K7[0]],minlength=24)[:24])
print('exact word means    ',np.round(sv,4))
