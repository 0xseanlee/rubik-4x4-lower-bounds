# net gain gamma - s*KL of a tilted cluster for the entropic-independence (Hoelder with p = 1+s) route, exact 5-piece densities
import numpy as np
for f in ('../sem2/lab_w6_w8_w4_w2_k1_35.bin','../sem2/lab_w2_w5_w3_k0_k2_35.bin'):
    a=np.fromfile(f,dtype=np.float32).astype(float); a=a[a>0]; a/=a.mean(); l=np.log(a)
    for s in (0.0,0.005,0.01,0.02,0.043):
        best=(0,0)
        for b in np.exp(np.linspace(np.log(4),np.log(512),57)):
            w=-b*(l-l.min()); p=1+s; h=np.exp(w); g=-(np.log((a*h**p).mean())/p-np.log(h.mean())); best=max(best,(g,b))
        print(f.split('/')[-1],'s = %.3f : best net gain per five-piece cluster %.4f at beta %.0f ; six clusters: ratio %.3f'%(s,best[0],best[1],np.exp(-6*best[0])))
