# A 16-point set with no 4 collinear and no 6 pairwise visible points

The Big-Line-Big-Clique conjecture (Kára, Pór and Wood, 2005) says every large enough finite planar point set has ℓ collinear points or k pairwise visible points. Two points are visible if no other point of the set lies on the open segment between them.

For ℓ = 4, k = 6, write N(4,6) for the least n such that every set of n points has 4 collinear or 6 pairwise visible points. N(4,6) is finite (Bonnet, arXiv:2608.19468), and N(4,6) ≤ 880 (Cambie, arXiv:2609.21035). Cambie writes that the exact value is "somewhere between 16 and 600", with no construction given.

## The set

16 integer points on an 8×8 grid:

```
(0,0) (0,1) (1,1) (1,3) (2,3) (2,6) (2,7) (3,4)
(3,5) (3,7) (4,3) (4,4) (4,6) (6,4) (6,5) (7,5)
```

It has no 4 collinear points and no 6 pairwise visible points, so **N(4,6) ≥ 17**.

## Check it yourself

```
python verify.py
```

Standard library only, exact integer arithmetic. It tests every 4-subset for collinearity and every 6-subset for pairwise visibility directly. Output:

```
points: 16
4-point collinear subsets: 0
visible pairs: 99 of 120 (blocked: 21)
pairwise-visible 5-sets: 216
pairwise-visible 6-sets: 0
VALID
```

## How it was found, and what else was tried

Found by randomized local search on integer grids. Further searches, all finding no 17-point set:

- simulated annealing on 8×8 to 12×12 grids (best: 16 on 8×8, 15 on the rest)
- plateau search from this set on 10×10 to 14×14 grids: no point can be added, and no one-point swap gives another valid 16-point set (this set is locally rigid)
- multi-start iterated greedy search on 8×8 to 12×12 grids for about 12 minutes: best 16, five distinct 16-point sets up to translation
- a lazy SAT encoding (CaDiCaL) timed out on every grid tried; it proves nothing either way

None of this shows N(4,6) = 17. A 17-point set may exist on larger grids or off the integer lattice.

Raw search outputs are in `data/`.

## Status

Cambie's paper gives the lower figure of 16 with no construction or citation. As of 31 December 2026, he confirmed by email that he did not know of a 16-point example, so N(4,6) ≥ 17 improves the lower bound he had in mind by one. He noted it may have appeared elsewhere in the meantime; a literature search found no published construction.

No 17-point set has been found, and none is claimed.
