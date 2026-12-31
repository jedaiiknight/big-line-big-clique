# A new point q on <=1 line through pairs {a,b} of P hides from at most ONE point of P and blocks at most ONE pair.
# Such q is addable only if some vertex v (or none) + some pair e hits every visible 5-set. (superset test => safe)
import sys,ast,itertools
sys.path[:0]=['..']; import verify as V
for l in sys.stdin:
    P=ast.literal_eval(l)
    vis={frozenset(e) for e in itertools.combinations(P,2) if not any(V.strictly_between(*e,r) for r in P)}
    K=[set(c) for c in itertools.combinations(P,5) if all(frozenset(e) in vis for e in itertools.combinations(c,2))]
    bad=min(sum(1 for k in K if v not in k and not set(e)<=k) for v in P for e in itertools.combinations(P,2))
    print(len(P),"verify:",V.check(P)[:2],"visible 5-sets:",len(K),"min left after best hit:",bad,"=> no generic extension" if bad else "=> CHECK")
