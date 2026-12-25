# Does the 7*729 quotient (or 7!/k variants) suffice for SSTM>=33 (budget 32), BTM>=30 (29), OBTM>=36 (35)?
import re,sys
src=open(sys.argv[1]).read()
pre=src.split("# Axis blocks in the frame")[0]; exec(pre)
import itertools
def layersets(m):
    if m=='SSTM': return [(k,) for k in range(4)]
    if m=='BTM': return [tuple(range(i,j)) for i in range(4) for j in range(i+1,5) if j-i<4]
    return [tuple(range(i,j)) for i in range(4) for j in range(i+1,5) if j-i<4 and (i==0 or j==4)]
def norm(e): return tuple((x-e[0])%4 for x in e[1:])
def dist(m):
    st={norm([r if k in ls else 0 for k in range(4)]) for ls in layersets(m) for r in (1,2,3)}
    d={(0,0,0):0}; fr=[(0,0,0)]
    while fr:
        nx=[]
        for u in fr:
            for s in st:
                v=tuple((x+y)%4 for x,y in zip(u,s))
                if v not in d: d[v]=d[u]+1; nx.append(v)
        fr=nx
    return d,len(st)
rest=src.split("# Corner quotient")[1]; rest="# "+rest.split("def full_group")[0].split("for tracked in range(7):")[0]; exec(rest)
pop=720*factorial(24)*(factorial(24)//factorial(4)**6)
for m,B in (('SSTM',32),('BTM',29),('OBTM',35)):
    d,n=dist(m); cnt=Counter((c,u[2]) for u,c in d.items() if c)
    best=[]
    for tracked in range(7):
        s0=(tracked,(0,)*7); states={s0:0}; order=[s0]
        for s in order:
            for a in range(3):
                t=move(a,s)
                if t not in states: states[t]=len(order); order.append(t)
        inv=[[0]*5103 for _ in range(3)]
        for i,s in enumerate(order):
            for a in range(3): inv[a][states[move(a,s)]]=i
        pre=[[list(range(5103))] for _ in range(3)]
        for a in range(3):
            for _ in range(3): pre[a].append([inv[a][x] for x in pre[a][-1]])
        delta=[1]+[0]*5102; av=[[delta]*3]; tot=delta[:]
        for k in range(1,B+1):
            E=[]
            for a in range(3):
                e=[0]*5103
                for (c,r),q in cnt.items():
                    if c<=k:
                        sv,pr=av[k-c][a],pre[a][r]; e=[x+q*sv[pr[i]] for i,x in enumerate(e)]
                E.append(e)
            av.append([[x+y for x,y in zip(E[(a+1)%3],E[(a+2)%3])] for a in range(3)])
            tot=[t+x+y+z for t,x,y,z in zip(tot,*E)]
        best.append(min(tot)/pop)
    print(m,'moves',n,'budget',B,'min words/population per tracked corner',[f'{b:.5f}' for b in best],flush=True)
