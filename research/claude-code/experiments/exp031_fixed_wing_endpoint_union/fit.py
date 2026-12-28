import numpy as np,re,sys
for fn in sys.argv[1:]:
    J=[];y=[];s=[];yc=[];sc=[]
    for l in open(fn):
        m=re.match(r'\s*(\d+)\s+(\d+)\s+([\d.]+) \+- ([\d.]+)\s+([\d.]+) \+- ([\d.]+)',l)
        if m and int(m[1])<=8:
            j=int(m[1]);J.append(j);y.append(np.log(float(m[3])));s.append(max(float(m[4]),1e-4)/float(m[3]));yc.append(np.log(float(m[5])));sc.append(max(float(m[6]),1e-4)/float(m[5]))
    if len(J)<4: continue
    J=np.array(J,float)
    for nm,Y,E,base in (('words',y,s,17.843812),('path classes',yc,sc,3.986578)):
        for deg in (1,2):
            E=np.array(E); A=np.vander(J,deg+1)/E[:,None]; c,res,_,_=np.linalg.lstsq(A,np.array(Y)/E,rcond=None); C=np.linalg.inv(A.T@A); v=np.vander([24.],deg+1)[0]; p=v@c; e=np.sqrt(v@C@v)
            print(fn,nm,'degree',deg,': log density extrapolated to 24 agreements %.3f +- %.3f (statistical) -> %.2f per colouring'%(p,e,base*np.exp(p)))
