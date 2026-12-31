# A 19-point set with no 4 collinear and no 6 pairwise visible points

N(4,6) is the least n such that every set of n points in the plane has 4 collinear points or 6 pairwise visible points. Two points are visible if no other point of the set lies strictly between them.

The big-line-big-clique conjecture (Kára, Pór and Wood, 2005) says such a threshold exists for every pair of sizes. Two proofs of the full conjecture were posted on 13 December 2026: Neel Sarkar (arXiv:2612.20478) and Scott Duke Kominers (Hexagon 2612.01532), each with a public Lean formalization. We have not checked either proof or rerun the Lean checks. Both show that a threshold exists without giving its size, so the exact value of N(4,6) is still undetermined.

Known for this case: N(4,6) is finite (Bonnet, arXiv:2608.19468) and N(4,6) <= 880 (Cambie, arXiv:2609.21035). With the set below, 20 <= N(4,6) <= 880.

**This repository: N(4,6) >= 20**, by the 19-point set

    (0,0) (10,10) (16,19) (17,20) (18,17) (18,22) (18,29) (19,16) (20,14) (20,20)
    (20,26) (21,24) (22,11) (22,18) (22,23) (23,20) (24,21) (26,24) (32,28)

Run `python verify.py` (standard library only, exact integers, every subset tested).

## Why it works

The points split into colour classes of sizes 4,4,4,4,3, and two points are blocked exactly when they have the same colour. The visibility graph is the complete 5-partite graph K(4,4,4,4,3), so 6 visible points would need 6 colours. In the language of Aloupis, Ballinger, Collette, Langerman, Pór and Wood ("Blocking coloured point sets", arXiv:1002.0190) it is a {4,4,4,4,3}-blocked set.

Each colour class can be listed and checked by hand; see `CLASSES` in `verify.py`.

## Results

| Claim | Status |
|---|---|
| N(4,6) >= 20 | proved by the set above |
| Largest valid set on an 8x8 grid is 16 | exhaustive computer search (`search/ex.cpp`) |
| Largest valid set on an 8x9 grid is 16, on 9x9 is 17 | same |
| A 20-point set | not found; not ruled out |

The 17-point set on the 9x9 grid is symmetric under quarter turns, with visibility graph K(4,4,4,4,1).

The exhaustive search adds points left to right. Visibility among the first m points in that order depends only on those m points, so an invalid prefix can be discarded. It was cross-checked against plain brute force on 3x4, 4x4 and 5x4 grids (9, 10, 12).

## What was tried for 20

- Coloured annealing, 5 colours, grids 30x30 to 125x125, about 20 minutes on 8 cores: one near miss with a single bad pair, no valid set. No single-point swap repairs it, over all intersection points of lines through its pairs.
- Exact extension and one-point swaps of known 18- and 19-point sets using all rational intersection points (`search/walk.cpp`; coordinates up to 300 in the longest run): over 7,000 further 19-point sets, no 20-point set.
- 5-fold rotational symmetry with coordinates in Z[zeta_5] (`search/pent.cpp`, short runs): 15-point sets are easy, none with 16, 20 or 21.

These are failed searches, not proofs.

## Relation to earlier work

arXiv:1002.0190 shows five classes of 3 can be blocked (its Proposition 12), which already implies N(4,6) >= 16. Hujter and Kisfaludi-Bak (arXiv:1410.7273) study the 5-colour case and give an upper bound but no 5-colour construction. We found no published set with 16 or more points; a literature search cannot rule one out.

An earlier version of this repository gave a 16-point set (N(4,6) >= 17) and described it as rigid. 16-point sets turn out to be plentiful.
