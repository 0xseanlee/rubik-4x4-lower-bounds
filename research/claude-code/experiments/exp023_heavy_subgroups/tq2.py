import numpy as np
exec(open('tq.py').read().split("rho=2.2571142498;")[0].replace("sys.argv[1]","'40000'").replace("len(sys.argv)>1","True"))
rho=2.2571142498
u=np.sort(np.fromfile('uL.f32',dtype=np.float32)); w=np.sort(np.fromfile('wL.f32',dtype=np.float32))
ed=np.concatenate([[-9],np.linspace(-1.1,2.2,34),[9]]); hu=np.histogram(u,ed)[0]; hw=np.histogram(w,ed)[0]; r=hw/hu
mid=np.array([u[(u>=a)&(u<b)].mean() for a,b in zip(ed[:-1],ed[1:])])
print('calibration r(L) vs exp(L):',[(round(m,2),round(x,3),round(np.exp(m),3)) for m,x in list(zip(mid,r))[::5]],'last bin',mid[-1].round(3),r[-1].round(3),hu[-1])
D0=np.array([tuple(p) for p in states]); r0=np.load('tq_res.npy')[:,0]; o=np.argsort(r0)
Wp,Cp=sample(S); out=[]
for i in list(o[:3])+[o[40],o[80],o[120]]+list(o[-2:]):
    L=en(Wp,Cp,states[i]).sum(1); lin=np.interp(L,mid,np.log(r)); lin=np.where(L>mid[-1],np.log(r[-1])+(L-mid[-1]),lin); y=np.exp(lin)
    cap=np.exp(np.interp(L,mid,np.log(r))) # flat beyond last bin: conservative
    print('exp(L) %.4f  calibrated %.4f +- %.4f (flat-capped %.4f)  x rho = %.3f (capped %.3f); frac L>%.2f: %.4f'%(np.exp(L).mean(),y.mean(),y.std()/np.sqrt(S),cap.mean(),y.mean()*rho,cap.mean()*rho,mid[-1],(L>mid[-1]).mean()),flush=True)
