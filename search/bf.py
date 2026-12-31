# brute-force cross-check of the exact search on tiny grids (max = largest m with a valid m-subset; valid sets shrink one point at a time)
import itertools,sys; sys.path[:0]=['..']; import verify as V
def valid(P):
    if any(V.collinear(*q[:3]) and V.collinear(q[0],q[1],q[3]) for q in itertools.combinations(P,4)): return False
    vis={(p,q) for p,q in itertools.combinations(P,2) if not any(V.strictly_between(p,q,r) for r in P)}
    return not any(all(e in vis for e in itertools.combinations(c,2)) for c in itertools.combinations(P,6))
for w,h in ((3,4),(4,4),(5,4)):
    G=[(x,y) for x in range(w) for y in range(h)]
    m=8
    while any(valid(S) for S in itertools.combinations(G,m+1)): m+=1
    print(w,h,"brute-force max",m,flush=True)
