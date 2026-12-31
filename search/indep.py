# independent checker: different method (reduced directions + fractions-free gcd, Bron-Kerbosch max clique)
import sys,ast
from math import gcd
from collections import defaultdict
def analyse(P):
    P=[tuple(p) for p in P]; assert len(set(P))==len(P); n=len(P); adj={i:set() for i in range(n)}; maxline=2
    for i,(x,y) in enumerate(P):
        lines=defaultdict(int); near={}
        for j,(u,v) in enumerate(P):
            if i==j: continue
            dx,dy=u-x,v-y; g=gcd(dx,dy); d=(dx//g,dy//g)
            lines[max(d,(-d[0],-d[1]))]+=1
            if d not in near or g<near[d][0]: near[d]=(g,j)
        maxline=max(maxline,1+max(lines.values()))
        for g,j in near.values(): adj[i].add(j)
    assert all(i in adj[j] for i in adj for j in adj[i])
    best=[0]
    def bk(r,p,x):
        if not p and not x: best[0]=max(best[0],r); return
        u=max(p|x,key=lambda t:len(adj[t]&p))
        for v in list(p-adj[u]): bk(r+1,p&adj[v],x&adj[v]); p=p-{v}; x=x|{v}
    bk(0,set(range(n)),set())
    return n,maxline,best[0],sum(map(len,adj.values()))//2
if __name__=="__main__":
    for l in sys.stdin:
        if '[' in l:
            P=ast.literal_eval(l[l.index('['):l.rindex(']')+1]); print("n=%d max line=%d max visible clique=%d visible pairs=%d"%analyse(P),"VALID" if analyse(P)[1]<4 and analyse(P)[2]<6 else "INVALID")
