# Hoelder / entropic-independence route (p = 1+s) with six REAL disjoint five-piece clusters c0..c5 (30 of the 31 wings and corners), exact single-cluster densities (lab6.cpp).
# Slot exclusion between the clusters is ignored here; six.cpp shows that it cancels between the word law and the uniform law for moderate tilts.
import numpy as np
C=[]
for j in range(6):
    a=np.sort(np.fromfile('c%d.bin'%j,dtype=np.float32).astype(float)); a=a[a>0]; C.append(a/a.mean())
print('coldest densities:',[float(round(a.min(),4)) for a in C],'product %.4f'%np.prod([a.min() for a in C]))
print('same distribution within the classes {c0,c1,c3} and {c2,c4,c5}: largest relative difference of the sorted densities %.1e'%max(np.abs(C[i]/C[j]-1).max() for i,j in ((0,1),(0,3),(2,4),(2,5))))
L=[]
for a in (C[0],C[2]):
    l=np.log(a); e=np.linspace(l.min(),l.max(),400001); n,_=np.histogram(l,e); m,_=np.histogram(l,e,weights=l); k=n>0; L.append((n[k]/n.sum(),m[k]/n[k]))      # bins of width < 4e-6 in ln r
for s in (0.0,0.0005,0.001,0.002,0.003,0.004,0.005,0.0055,0.0075,0.01,0.02):
    tot=kl=0; bs=[]
    for w,l in L:
        best=(-1,0,0)
        for b in np.exp(np.linspace(np.log(4),np.log(512),57)):
            t=-b*(l-l.min()); h=np.exp(t); p=1+s; Eh=(w*h).sum(); g=-(np.log((w*np.exp(l)*h**p).sum())/p-np.log(Eh))
            if g>best[0]: best=(g,b,(w*h*(t-np.log(Eh))).sum()/Eh)
        tot+=3*best[0]; bs.append(round(best[1])); kl+=3*best[2]
    print('s = %.4f: ratio %.4f  (beta %s, sum of KL %.1f nats)'%(s,np.exp(-tot),bs,kl))
