from tqproj2 import *
c,r=load('CEN2'); d=dict(zip(c.tolist(),r.tolist())); st=int(c[0]); v=np.array([d[m] for m in all3]); keep=np.array([bin(m&st).count('1') for m in all3]); o=np.argsort(-v)
print('start mask kept centres histogram and mean R in T_q classes:'); 
for k in range(9):
    s=keep==k
    if s.any(): print('  %d of 8 in place: %d classes, mean R %.4f, share of mean %.4f'%(k,s.sum(),v[s].mean(),v[s].sum()/len(v)))
print('top classes',[(round(v[i],2),int(keep[i])) for i in o[:16]])
for t in (0,1,4,16,64,256): print('without top %d: mean R %.5f'%(t,np.delete(v,o[:t]).sum()/(len(v)-t)))
u=r.copy(); q=np.sort(u)[::-1]; print('uniform: top classes',q[:8].round(2),' share of total mass in classes with R>2: %.4f, fraction of classes %.5f'%(u[u>2].sum()/len(u),(u>2).mean()))
