# Exact check (double precision) of the identities used in BARRIER_007 on three one-piece clusters: wings 0 and 1 and one corner (24^3 states), OBTM words of cost <= D.
import numpy as np, sys
D=int(sys.argv[1]) if len(sys.argv)>1 else 35
pm=np.fromfile('../p7/perms.bin',dtype=np.int32).reshape(3,3,3,24); K7=np.fromfile('../p7/energy_D35.bin',dtype=np.int32)[24:31]
def P(t,ax,x,y,z): # rotation of layers >=1 by x, >=2 by y, >=3 by z
    r=np.arange(24)
    for cu,k in ((0,x),(1,y),(2,z)):
        for _ in range(k):
            for l in range(cu,3): r=pm[t][ax][l][r]
    return r
S=[]; # syllables: axis, cost, perm on wings, perm on corners
for ax in range(3):
    for s in range(1,64):
        x,y,z=s&3,s>>2&3,s>>4&3; S.append((ax,(x>0)+(y>0)+(z>0),P(0,ax,x,y,z),P(2,ax,x,y,z)))
nk={1:9,2:27,3:27}; N=[1]
for c in range(1,D+1): N.append(1+sum(2*nk[k]*N[c-k] for k in (1,2,3) if k<=c))
L=1+sum(3*nk[k]*N[D-k] for k in (1,2,3)); print('|L| =',L)
clus=[(0,0),(0,1),(2,int(K7[3]))] # (type, home)
usize=[24,24,21]
adm=[np.ones(24,bool),np.ones(24,bool),np.zeros(24,bool)]
# one-cluster densities at D
def fwd(c): # law of one piece after a word: V[a][c] mass by last axis and cost, count normalised by |L|
    t,o=c; V=np.zeros((3,D+1,24)); 
    for cost in range(1,D+1):
        for ax,k,pw,pk in S:
            if k>cost: continue
            p=pw if t==0 else pk
            if cost==k: V[ax,cost,p[o]]+=1
            else:
                src=V[:,cost-k].sum(0)-V[ax,cost-k]; np.add.at(V[ax,cost],p,src)
    return V
r=[]
for i,c in enumerate(clus):
    V=fwd(c); tot=V.sum((0,1)); tot[c[1]]+=1; adm[i]=tot>0; usize[i]=int(adm[i].sum()); r.append(tot/float(L)*usize[i])
print('states per cluster',usize,' r min/max',[ (round(x[x>0].min(),6),round(x.max(),6)) for x in r])
# weights: h_j = cold tilt r_j^(-beta) normalised under the uniform law
beta=8.; h=[]
for i in range(3):
    w=np.where(adm[i],np.maximum(r[i],1e-300)**(-beta),0.); h.append(w/(w.sum()/usize[i]))
# backward single-cluster functions G[j][a][c][x]
G=[np.zeros((3,D+1,24)) for _ in clus]
for j,(t,o) in enumerate(clus):
    for c in range(D+1):
        for a in range(3):
            g=h[j].copy()
            for ax,k,pw,pk in S:
                if ax==a or k>c: continue
                g=g+N[c-k]*1.0*G[j][ax][c-k][pw if t==0 else pk]
            G[j][a][c]=g/float(N[c])
def start(fun): # average over the first letter
    s=fun(None,0,None)
    for ax,k,pw,pk in S: s=s+float(N[D-k])*fun(ax,k,(pw,pk))
    return s/float(L)
E1=[start(lambda ax,k,p,j=j: h[j][clus[j][1]] if ax is None else G[j][ax][D-k][p[0 if clus[j][0]==0 else 1][clus[j][1]]]) for j in range(3)]
print('E_w[h_j] =',E1,' check with r:',[float((r[j]*h[j]).sum()/usize[j]) for j in range(3)])
# joint law of the three pieces: V3[a][c] (24,24,24) = number of words of cost c, last axis a (normalised by |L|)
o=[c[1] for c in clus]; V3=np.zeros((3,D+1,24,24,24)); 
inv=lambda p: np.argsort(p)
IS=[(ax,k,inv(pw),inv(pk)) for ax,k,pw,pk in S]
for cost in range(1,D+1):
    for (ax,k,pw,pk),(ax_,k_,iw,ik) in zip(S,IS):
        if k>cost: continue
        if k==cost: V3[ax,cost,pw[o[0]],pw[o[1]],pk[o[2]]]+=1
        else:
            src=V3[:,cost-k].sum(0)-V3[ax,cost-k]; V3[ax,cost]+=src[np.ix_(iw,iw,ik)]
J=V3.sum((0,1)); J[o[0],o[1],o[2]]+=1; J/=float(L); H=h[0][:,None,None]*h[1][None,:,None]*h[2][None,None,:]
Ew=float((J*H).sum()); print('sum of joint law',J.sum(),' E_w[h1 h2 h3] = %.12f, product of E_w[h_j] = %.12f, difference %.6e'%(Ew,np.prod(E1),Ew-np.prod(E1)))
# decoupling identity: difference = sum over visited grammar states of the one-letter defect of products of single-cluster functions
def defect(a,c):
    s=H.copy(); 
    for ax,k,pw,pk in S:
        if ax==a or k>c: continue
        A=G[0][ax][c-k][pw];B=G[1][ax][c-k][pw];C=G[2][ax][c-k][pk]; s+=float(N[c-k])*A[:,None,None]*B[None,:,None]*C[None,None,:]
    return s/float(N[c])-G[0][a][c][:,None,None]*G[1][a][c][None,:,None]*G[2][a][c][None,None,:]
tot=0; per=np.zeros(D+1); un=np.zeros(D+1)
# start letter
d0=start(lambda ax,k,p: np.prod([h[j][o[j]] for j in range(3)]) if ax is None else np.prod([G[j][ax][D-k][p[0 if clus[j][0]==0 else 1][o[j]]] for j in range(3)]))-np.prod(E1); tot+=d0
AD=adm[0][:,None,None]*adm[1][None,:,None]*adm[2][None,None,:]
for c in range(D):
    for a in range(3):
        d=defect(a,c); vis=V3[a][D-c]*float(N[c])/float(L); q=float((vis*d).sum()); tot+=q; per[c]+=q; un[c]+=float(np.sqrt((d*d*AD).sum()/np.prod(usize)))/3
print('decoupling sum = %.6e  (start letter %.3e)  identity error %.2e'%(tot,d0,tot-(Ew-np.prod(E1))))
print('contribution by remaining cost 0..12:',' '.join('%.2e'%x for x in per[:13])); print('L2(uniform) norm of the defect, remaining cost 0..12:',' '.join('%.3f'%x for x in un[:13]))
np.save('J3.npy',J)
