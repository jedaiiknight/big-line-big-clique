import sys,ast,itertools
from fractions import Fraction as F
from collections import defaultdict
sys.path.insert(0,'.'); from indep import analyse
def scale(P):
    from math import lcm
    L=1
    for x,y in P: L=lcm(L,F(x).denominator,F(y).denominator)
    return [(int(x*L),int(y*L)) for x,y in P]
def lines(P):
    S=set()
    for (a,b),(c,d) in itertools.combinations(P,2):
        A=d-b;B=a-c;C=A*a+B*b
        from math import gcd
        g=gcd(gcd(A,B),C); A//=g;B//=g;C//=g
        if A<0 or (A==0 and B<0): A,B,C=-A,-B,-C
        S.add((A,B,C))
    return S
def ext(P):
    L=list(lines(P)); c=set()
    for (A,B,C),(D,E,G) in itertools.combinations(L,2):
        d=A*E-B*D
        if d: c.add((F(C*E-B*G,d),F(A*G-C*D,d)))
    c-=set((F(x),F(y)) for x,y in P); return c
if __name__=="__main__":
  for l in sys.stdin:
    P=ast.literal_eval(l); c=ext(P); best=99;ok=[]
    for q in c:
        Q=scale(list(P)+[q]); n,m,w,_=analyse(Q)
        if m<4 and w<6: ok.append(q)
    print(len(c),"rational candidates; extendable by:",[(str(a),str(b)) for a,b in ok][:5],flush=True)
