import numpy as np, os
for f,m in (('../sem2/lab_w0_w1_w2_35.bin',3),('../sem2/lab_w8_w2_w0_35.bin',3),('../sem2/lab_w12_w18_w8_k3_35.bin',4),('../sem2/lab_w2_w5_w3_k0_k2_35.bin',5),('../sem2/lab_w6_w8_w4_w2_k1_35.bin',5),('labx_w0_w1_w2_x0_x6_35.bin',5),('labx_w0_w2_w1_w4_x0_35.bin',5)):
    if not os.path.exists(f): continue
    a=np.fromfile(f,dtype=np.float32).astype(float); a=a[a>0]; a/=a.mean(); l=np.log(a); print('%-36s states %8d  Var_u ln r = %.6f  mean ln r = %.6f  min r = %.4f  max r = %.3f'%(os.path.basename(f),a.size,l.var(),l.mean(),a.min(),a.max()))
    for b in (8,32,128):
        w=np.exp(-b*(l-l.min())); h=w/w.mean(); print('      beta %3d: -ln E_w h = %.4f, KL(nu|w) = %.3f, |h|_2 = %.2f'%(b,-np.log((a*h).mean()),(h*(np.log(h)-l)).mean() if False else ((h*np.log(np.maximum(h,1e-300))).mean()-(h*l).mean()),np.sqrt((h*h).mean())))
