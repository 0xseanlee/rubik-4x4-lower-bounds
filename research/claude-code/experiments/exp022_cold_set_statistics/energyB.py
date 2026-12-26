import numpy as np, sys
from modelB import *
D=int(sys.argv[1]) if len(sys.argv)>1 else 35
Z=np.load('pairsBTM_D%d.npz'%D); tot=Z['WC'].sum(1)[0]
face=np.array([[2*i+(p[i]==3) for i in range(3) if p[i] in(0,3)][0] for p in C])
fc=[np.where(face==k)[0] for k in range(6)]
Kst0=[i for i,s in enumerate(Kst) if s[1][0]==0 and s[0]!=(0,0,0)]  # reference sticker of 7 free corners
def R(k): return Z[k].reshape(24,24,24,24)/tot
# singles
r1W=np.einsum('ijkl->ik',R('WC'))[:, :]/24*24  # sum over l; average over j
r1W=R('WC')[:,0].sum(2)*24
r1Cl=R('WC')[0].sum(1)*24
r1C=np.array([r1Cl[fc[k]].mean(0) for k in range(6)])
r1K=np.array([R('WK')[0,s].sum(0)*21 for s in Kst0])
with np.errstate(divide='ignore',invalid='ignore'):
    # pair ratios
    ww=R('WW')*24*23/(r1W[:,None,:,None]*r1W[None,:,None,:])
    wc=np.stack([R('WC')[:,fc[k]].mean(1) for k in range(6)],1)*576/(r1W[:,None,:,None]*r1C[None,:,None,:])
    cc=np.zeros((6,6,24,24))
    rc=R('CC')
    for a in range(6):
        for b in range(6):
            m=[rc[i,j] for i in fc[a] for j in fc[b] if i!=j]
            cc[a,b]=np.mean(m,0)*24*23
    cc/= (r1C[:,None,:,None]*r1C[None,:,None,:])
    wk=R('WK')[:,Kst0]*24*21/(r1W[:,None,:,None]*r1K[None,:,None,:])
    ck=np.stack([R('CK')[fc[k]][:,Kst0].mean(0) for k in range(6)],0)*24*21/(r1C[:,None,:,None]*r1K[None,:,None,:])
    kk=R('KK')[Kst0][:,Kst0]*21*18/(r1K[:,None,:,None]*r1K[None,:,None,:])
def L(a):
    with np.errstate(divide='ignore',invalid='ignore'):
        l=np.log(a)
    l[~np.isfinite(l)]=0
    return l
arrs={n:L(a) for n,a in dict(w=r1W,c=r1C,k=r1K,ww=ww,wc=wc,cc=cc,wk=wk,ck=ck,kk=kk).items()}
for n,l in arrs.items(): print(n,l.shape,'min %.4f max %.4f rms %.5f'%(l.min(),l.max(),np.sqrt((l**2).mean())))
n2=lambda x,m: np.sqrt((x**2).mean()*m)
print('rms contributions to log R: ww %.4f wc %.4f cc %.4f wk %.4f ck %.4f kk %.4f w %.4f k %.4f'%(n2(arrs['ww'],276),n2(arrs['wc'],576),n2(arrs['cc'],276),n2(arrs['wk'],168),n2(arrs['ck'],168),n2(arrs['kk'],21),n2(arrs['w'],24),n2(arrs['k'],7)))
with open('energyBTM_D%d.bin'%D,'wb') as f:
    np.array(face,dtype=np.int32).tofile(f)
    K7=np.array(Kst0,dtype=np.int32); K7.tofile(f)
    # sticker table: cubie idx and axis
    cu=[p for p in K]; np.array([[cu.index(s[0]),s[1][0]] for s in Kst],dtype=np.int32).tofile(f)
    for n in ('w','c','k','ww','wc','cc','wk','ck','kk'): arrs[n].astype(np.float64).tofile(f)
