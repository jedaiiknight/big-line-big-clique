"""Brute-force check of a planar point set for the (4 collinear, 6 visible) case
of the Big-Line-Big-Clique conjecture.

Checks, by testing every subset directly (no shortcuts):
  1. no 4 points are collinear
  2. no 6 points are pairwise visible
     (p and q are visible if no other point of the set lies on the open segment pq)

Exact integer arithmetic only. Standard library only. Run:  python verify.py
"""
import itertools

NINETEEN = [(0, 0), (10, 10), (16, 19), (17, 20), (18, 17), (18, 22), (18, 29),
            (19, 16), (20, 14), (20, 20), (20, 26), (21, 24), (22, 11),
            (22, 18), (22, 23), (23, 20), (24, 21), (26, 24), (32, 28)]

# The same 19 points in five colour classes. Two points are blocked from each
# other exactly when they share a class (visibility graph = K(4,4,4,4,3)).
CLASSES = [
    [(10, 10), (18, 22), (22, 18), (26, 24)],
    [(16, 19), (19, 16), (21, 24), (24, 21)],
    [(17, 20), (20, 14), (20, 26), (23, 20)],
    [(18, 17), (18, 29), (22, 11), (22, 23)],
    [(0, 0), (20, 20), (32, 28)],
]

# 17 points on a 9x9 grid, symmetric under quarter turns about (4,4)
SEVENTEEN = [(0, 2), (0, 5), (1, 4), (2, 2), (2, 6), (2, 8), (3, 0), (4, 1),
             (4, 4), (4, 7), (5, 8), (6, 0), (6, 2), (6, 6), (7, 4), (8, 3),
             (8, 6)]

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


def report(name, pts):
    n4, n6, n5, nvis = check(pts)
    pairs = len(pts) * (len(pts) - 1) // 2
    print(f"== {name}: {len(pts)} points")
    print(f"4-point collinear subsets: {n4}")
    print(f"visible pairs: {nvis} of {pairs} (blocked: {pairs - nvis})")
    print(f"pairwise-visible 5-sets: {n5}")
    print(f"pairwise-visible 6-sets: {n6}")
    print("VALID" if n4 == 0 and n6 == 0 else "NOT VALID")


def check_classes(classes):
    pts = [p for c in classes for p in c]
    colour = {p: i for i, c in enumerate(classes) for p in c}
    return all((colour[p] == colour[q]) ==
               any(strictly_between(p, q, r) for r in pts)
               for p, q in itertools.combinations(pts, 2))


if __name__ == "__main__":
    report("NINETEEN", NINETEEN)
    assert sorted(p for c in CLASSES for p in c) == sorted(NINETEEN)
    print("blocked exactly within colour classes:", check_classes(CLASSES))
    report("SEVENTEEN", SEVENTEEN)
    report("SIXTEEN", SIXTEEN)
