# exhaustive check that the audit counterexample is 1-Lipschitz and that its maximum 5.5 is attained at a reachable position (BTM, DBL anchored)
exec(open('audit_sep.py').read().split("corn={k")[0])
def table(kind,start,wo,wi,colour):
    P=[(wo if m[0] else wi,comp(kind,*m[1:])) for m in moves]; canon=(lambda t:tuple(sorted(t))) if colour else (lambda t:t)
    d={canon(tuple(start)):0}; b={0:[canon(tuple(start))]}
    while b:
        c=min(b); L=b.pop(c)
        for x in L:
            if d[x]<c: continue
            for w,p in P:
                y=canon(tuple(int(p[i]) for i in x))
                if d.get(y,1<<30)>c+w: d[y]=c+w; b.setdefault(c+w,[]).append(y)
    return d
faceC=[i for i,p in enumerate(C) if p[0]==3]; dK=table('K',kx[-2:],1,1,False); d2=table('C',faceC,1,2,True); d1=table('C',faceC,1,1,True)
worst=0
for m in moves:
    pk=comp('K',*m[1:]); pc=comp('C',*m[1:])
    a=max(dK[tuple(int(pk[i]) for i in x)]-dK[x] for x in dK); b=max(d2[tuple(sorted(int(pc[i]) for i in x))]-d2[x] for x in d2); worst=max(worst,(a+b)/2)
print('moves',len(moves),' max over moves of (max change of d_K + max change of d_2)/2 =',worst,'(<=1 means phi is 1-Lipschitz)')
print('diam d_K',max(dK.values()),' BTM diam of the centre set',max(d1.values()),' weighted diam',max(d2.values()),' max phi',(max(dK.values())+max(d2.values()))/2)
print('attained: a 2-corner state and a 4-centre set are independent coordinates (corner parity is free: 5 other movable corners; centres are colours), so both maxima occur together')
