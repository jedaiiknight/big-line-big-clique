"""Brute-force check of a planar point set for the (4 collinear, 6 visible) case
of the Big-Line-Big-Clique conjecture.

Checks, by testing every subset directly (no shortcuts):
  1. no 4 points are collinear
  2. no 6 points are pairwise visible
     (p and q are visible if no other point of the set lies on the open segment pq)

Exact integer arithmetic only. Standard library only. Run:  python verify.py
"""
import itertools

SIXTEEN = [(0, 0), (0, 1), (1, 1), (1, 3), (2, 3), (2, 6), (2, 7), (3, 4),
           (3, 5), (3, 7), (4, 3), (4, 4), (4, 6), (6, 4), (6, 5), (7, 5)]


def collinear(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]) == 0


def strictly_between(p, q, r):
    return (r != p and r != q and collinear(p, q, r)
            and min(p[0], q[0]) <= r[0] <= max(p[0], q[0])
            and min(p[1], q[1]) <= r[1] <= max(p[1], q[1]))


def check(points):
    pts = list(points)
    assert len(set(pts)) == len(pts), "duplicate points"
    four = [q for q in itertools.combinations(pts, 4)
            if collinear(*q[:3]) and collinear(q[0], q[1], q[3])]
    visible = {frozenset((p, q)) for p, q in itertools.combinations(pts, 2)
               if not any(strictly_between(p, q, r) for r in pts)}

    def clique(c):
        return all(frozenset(e) in visible for e in itertools.combinations(c, 2))

    five = sum(1 for c in itertools.combinations(pts, 5) if clique(c))
    six = sum(1 for c in itertools.combinations(pts, 6) if clique(c))
    return len(four), six, five, len(visible)


if __name__ == "__main__":
    n4, n6, n5, nvis = check(SIXTEEN)
    pairs = len(SIXTEEN) * (len(SIXTEEN) - 1) // 2
    print(f"points: {len(SIXTEEN)}")
    print(f"4-point collinear subsets: {n4}")
    print(f"visible pairs: {nvis} of {pairs} (blocked: {pairs - nvis})")
    print(f"pairwise-visible 5-sets: {n5}")
    print(f"pairwise-visible 6-sets: {n6}")
    print("VALID" if n4 == 0 and n6 == 0 else "NOT VALID")
