import numpy as np
exec(open('tq.py').read().split("rho=2.2571142498;")[0].replace("sys.argv[1]","'40000'").replace("len(sys.argv)>1","True"))
rho=2.2571142498
u=np.sort(np.fromfile('uL.f32',dtype=np.float32)); w=np.sort(np.fromfile('wL.f32',dtype=np.float32))
ed=np.concatenate([[-9],np.linspace(-1.1,2.2,34),[9]]); hu=np.histogram(u,ed)[0]; hw=np.histogram(w,ed)[0]; r=hw/hu
mid=np.array([u[(u>=a)&(u<b)].mean() for a,b in zip(ed[:-1],ed[1:])])
print('calibration r(L) vs exp(L):',[(round(m,2),round(x,3),round(np.exp(m),3)) for m,x in list(zip(mid,r))[::5]],'last bin',mid[-1].round(3),r[-1].round(3),hu[-1])
D0=np.array([tuple(p) for p in states]); r0=np.load('tq_res.npy')[:,0]; o=np.argsort(r0)
Wp,Cp=sample(S)
f=open('feats_D35.bin','rb'); nf=np.fromfile(f,np.int32,1)[0]; Fs=[]
for _ in range(nf): t=np.fromfile(f,np.int32,1)[0]; uu=np.fromfile(f,np.float64,576).reshape(24,24); vv=np.fromfile(f,np.float64,576).reshape(24,24); Fs.append((t,uu,vv))
sv=np.load('feats_s.npy'); nm=['WC0','WC1','WW0','CC0','CC1','WKo','dup','WKp','W1a','W1b','W1c']
hi=1.0; ref=np.exp(np.interp(hi,mid,np.log(r)))/np.exp(hi); lows=[]; 
def xi(t,uu,vv,P):
    A=Wp if t!=2 else Cp; B=Wp if t==0 else (Cp if t in(1,2) else np.broadcast_to(P,Wp.shape)); y=np.zeros(S)
    U_,s_,V_=np.linalg.svd(uu); U2,s2,V2=np.linalg.svd(vv); k=(s_>1e-9).sum(); k2=(s2>1e-9).sum()
    G=(V2[:k2].T)[B]                      # n x 24 x k2
    H=(U2[:,:k2]*s2[:k2])[A]              # n x 24 x k2
    # sum_{s,t} u[s,t] sum_m H[n,s,m] G[n,t,m]
    return np.einsum('nsm,st,ntm->n',H,uu,G,optimize=True)
base=[xi(*Fs[q],states[0]) if Fs[q][0]!=3 else None for q in range(nf)]
for i in list(o[:3])+[o[40],o[80],o[120]]+list(o[-2:]):
    L=en(Wp,Cp,states[i]).sum(1); y=np.where(L<hi,np.exp(np.interp(L,mid,np.log(r))),ref*np.exp(L))
    ex=np.array([ (base[q] if base[q] is not None else xi(*Fs[q],states[i])).mean() for q in range(nf)]); lin=1+sum(sv[q]*ex[q] for q in range(nf) if q!=6)
    print('exp(L)*rho %.3f | calibrated below L=1, scaled above: %.3f | <=2-body projection: %.4f x rho = %.3f'%(np.exp(L).mean()*rho,y.mean()*rho,lin,lin*rho),' mean xi:',dict(zip(nm,ex.round(3))) if i==o[0] else '',flush=True)
print('calibration factor at L=1: %.3f'%ref)
