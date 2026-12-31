import sys, itertools
def mul(a,b):
    ra,da=a; rb,db=b
    return (tuple(ra[rb[j]] for j in range(7)), tuple((da[rb[j]]+db[j])%3 for j in range(7)))
E=(tuple(range(7)),(0,)*7)
def sign(r):
    s=1; seen=set()
    for i in range(7):
        if i in seen: continue
        j=i; n=0
        while j not in seen: seen.add(j); j=r[j]; n+=1
        if n%2==0: s=-s
    return s
for blk in open(sys.argv[1]).read().strip().split('\n\n'):
    L=blk.split('\n'); name=L[0]
    gens=[(tuple(map(int,l.split()[:7])),tuple(map(int,l.split()[7:14]))) for l in L[1:] if not l.startswith('X')]
    H={E}; fr=[E]
    while fr:
        nx=[]
        for h in fr:
            for g in gens:
                k=mul(g,h)
                if k not in H: H.add(k); nx.append(k)
        fr=nx
    P={r for r,_ in H}; T=sorted(d for r,d in H if r==tuple(range(7)))
    orbs=[]; seen=set()
    for i in range(7):
        if i in seen: continue
        o={p[i] for p in P}; seen|=o; orbs.append(sorted(o))
    split = all(any(r==p and d==(0,)*7 for r,d in H) for p in P)
    print(name); print('  |H|',len(H),' |P|',len(P),' |T|',len(T),' orbits',orbs,' all even:',all(sign(r)==1 for r in P),' twist-free lift exists for every perm:',split)
    # basis of T
    basis=[]
    span={(0,)*7}
    for t in T:
        if t not in span:
            basis.append(t); span={tuple((a+k*b)%3 for a,b in zip(s,t)) for s in span for k in range(3)}
    print('  T basis',basis)
