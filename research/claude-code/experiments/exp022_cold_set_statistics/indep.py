# Independent re-evaluation of the score g on identical samples, sharing with mcF.cpp only the data that DEFINE g (tables in energy_D35.bin, feats_D35.bin, final_fit.npz).
# Cube simulation from geometry: stickers are 3-D points on a 4x4x4 cube, turned with integer rotation matrices; no use of model.py permutations or perms.bin.
import numpy as np, itertools
# conventions of the tables, taken only as an ordering of slots: product order of coordinates 0..3
cells=list(itertools.product(range(4),repeat=3)); ext=lambda p:sum(c in(0,3) for c in p)
W=[p for p in cells if ext(p)==2]; C=[p for p in cells if ext(p)==1]; K=[(p,a) for p in cells if ext(p)==3 for a in range(3)]
v=lambda p:np.array([2*c-3 for c in p])            # centred coordinates +-1, +-3
R=[np.array([[1,0,0],[0,0,-1],[0,1,0]]),np.array([[0,0,1],[0,1,0],[-1,0,0]]),np.array([[0,-1,0],[1,0,0],[0,0,1]])]  # +90 degrees about x,y,z
def turn(kind,ax,layer,sgn):
    M=R[ax] if sgn>0 else R[ax].T; idx={}
    L={'W':W,'C':C,'K':K}[kind]; loc={(x if kind!='K' else x):i for i,x in enumerate(L)}; out=np.arange(24)
    for i,x in enumerate(L):
        p=x[0] if kind=='K' else x
        if p[ax]!=layer: continue
        q=tuple(int((c+3)//2) for c in M@v(p))
        if kind=='K':
            n=np.zeros(3,int); n[x[1]]=1; m=M@n; out[i]=loc[(q,int(np.nonzero(m)[0][0]))]
        else: out[i]=loc[q]
    return out
f=open('energy_D35.bin','rb'); face=np.fromfile(f,np.int32,24); K7=np.fromfile(f,np.int32,7); st=np.fromfile(f,np.int32,48).reshape(24,2)
sh=dict(w=(24,24),c=(6,24),k=(7,24),ww=(24,24,24,24),wc=(24,6,24,24),cc=(6,6,24,24),wk=(24,7,24,24),ck=(6,7,24,24),kk=(7,7,24,24)); T={n:np.fromfile(f,np.float64,int(np.prod(s))).reshape(s) for n,s in sh.items()}
assert f.read()==b''
f=open('feats_D35.bin','rb'); nf=np.fromfile(f,np.int32,1)[0]; F=[(np.fromfile(f,np.int32,1)[0],np.fromfile(f,np.float64,576).reshape(24,24),np.fromfile(f,np.float64,576).reshape(24,24)) for _ in range(nf)]
b=np.load('final_fit.npz')['b']
corners=[p for p in cells if ext(p)==3]; stk={(p,a):i for i,(p,a) in enumerate(K)}
def fullcorner(Kp):   # all 24 corner stickers from 7 reference stickers: rigid motion of each cubie (proper rotation)
    n=len(Kp); out=np.tile(np.arange(24),(n,1))
    rots=[]
    for perm in itertools.permutations(range(3)):
        for s in itertools.product((1,-1),repeat=3):
            M=np.zeros((3,3),int)
            for i in range(3): M[perm[i],i]=s[i]
            if round(np.linalg.det(M))==1: rots.append(M)
    tab={}
    for h in K7:
        p,a=K[h]
        for M in rots:
            q=tuple(int((c+3)//2) for c in M@v(p)); im=[]
            for d in range(3): e=np.zeros(3,int); e[d]=1; im.append(stk[(q,int(np.nonzero(M@e)[0][0]))])
            tab.setdefault((h,im[a]),set()).add(tuple(im))
    for j,h in enumerate(K7):
        p,a=K[h]; m=np.zeros((24,3),int)
        for t in range(24):
            z=tab[(h,t)]; assert len(z)==1; m[t]=list(z)[0]
        for d in range(3): out[:,stk[(p,d)]]=m[Kp[:,j]][:,d]
    return out
def score(Wp,Cp,Kfull):
    n=len(Wp); i=np.arange(24); Kr=Kfull[:,K7]
    E=np.zeros((n,5)); E[:,0]=T['w'][i,Wp].sum(1); E[:,1]=T['c'][face,Cp].sum(1); E[:,4]=T['k'][np.arange(7),Kr].sum(1)
    for a in range(24):
        for q in range(a): E[:,0]+=T['ww'][a,q,Wp[:,a],Wp[:,q]]; E[:,1]+=T['cc'][face[a],face[q],Cp[:,a],Cp[:,q]]
        for q in range(24): E[:,2]+=T['wc'][a,face[q],Wp[:,a],Cp[:,q]]
        for q in range(7): E[:,3]+=T['wk'][a,q,Wp[:,a],Kr[:,q]]; E[:,4]+=T['ck'][face[a],q,Cp[:,a],Kr[:,q]]
    for a in range(7):
        for q in range(a): E[:,4]+=T['kk'][a,q,Kr[:,a],Kr[:,q]]
    X=[]
    for ty,u,w in F:
        A=Cp if ty==2 else Wp; B={0:Wp,1:Cp,2:Cp,3:Kfull}[ty]; y=np.zeros(n)
        for s in range(24): y+=(w[A[:,s]][np.arange(n)[:,None],B]*u[s]).sum(1)
        X.append(y)
    L=E.sum(1); z=[E[:,0],E[:,1],E[:,2],E[:,3]]+[X[j] for j in (0,1,2,3,4,5,7,8,9,10)]+[L]; m=len(z)
    q=np.ones(n)*b[0]; k=1
    for a in range(m): q+=b[k]*z[a]; k+=1
    for a in range(m-1):
        for c in range(a,m-1): q+=b[k]*z[a]*z[c]; k+=1
    assert k==len(b); return L,np.maximum(0,.443-np.exp(q))
if __name__=='__main__':
    TP={(k,ax,l):turn(k,ax,l,1) for k in 'WCK' for ax in range(3) for l in (1,2,3)}
    for tag in 'wu':
        r=np.fromfile('dump_%s.bin'%tag,np.int32).reshape(-1,95); x=np.fromfile('d_%s.f32'%tag,np.float32).reshape(-1,17).astype(float); assert len(r)==len(x)
        Wp,Cp,Kp,wd=r[:,:24],r[:,24:48],r[:,48:55],r[:,55:]
        if tag=='w':
            S={k:np.tile(np.arange(24),(len(r),1)) for k in 'WCK'}; cost=np.zeros(len(r),int); la=np.full(len(r),-1)
            for j in range(40):
                s=wd[:,j]; on=s>=0
                if not on.any(): break
                ax=s//64; t=[s%4,(s//4)%4,(s//16)%4]; assert (ax[on]!=la[on]).all(); la=np.where(on,ax,la); cost+=on*((t[0]!=0)*1+(t[1]!=t[0])+(t[2]!=t[1]))
                for a in range(3):
                    for l in range(3):
                        for e in range(3):
                            m=on&(ax==a)&(t[l]>e)
                            for k in 'WCK': S[k][m]=TP[k,a,l+1][S[k][m]]
            print('words: max cost',cost.max(),' states equal:',(S['W']==Wp).all(),(S['C']==Cp).all(),(S['K'][:,K7]==Kp).all())
        Kf=fullcorner(Kp)
        if tag=='w': print('corner reconstruction equal:',(Kf==S['K']).all())
        L,g=score(Wp,Cp,Kf); cols=[1,2,3,4,6,7,8,9,10,11,13,14,15,16]
        z=np.column_stack([x[:,cols],x[:,0]]); m=z.shape[1]; q=[np.ones(len(z))]+[z[:,i] for i in range(m)]; q+=[z[:,i]*z[:,j] for i in range(m-1) for j in range(i,m-1)]; g2=np.maximum(0,.443-np.exp(np.column_stack(q)@b))
        print(tag,'rows',len(r),' max |L-L\'| %.2e  max |g-g\'| %.2e  g>0: %d'%(abs(L-x[:,0]).max(),abs(g-g2).max(),(g>0).sum()))
