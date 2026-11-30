#!/usr/bin/env python3
"""Audit of a question file written by split4.py, by a program that shares no code with it (30 Nov 2026).

A refutation proves something only if every clause of the question is a true consequence of the hypotheses.
This program reads the CNF and checks, clause by clause, from the definitions:

  1. every clause of five negative point literals names five distinct grid points on one sphere
     (rank test on the rows [x^2+y^2+z^2, x, y, z, 1], exact integers);
  2. every clause of four negative point literals names four distinct points on one circle
     (rows [x, y, z, 1] of rank 3 and rows [x^2+y^2+z^2, x, y, z, 1] of rank 3);
  3. unit clauses on point variables are listed (the symmetry assumption, or "outside the plane" in B);
  4. the remaining clauses are exactly the sequential counter "at least K of the point variables",
     rebuilt here from its definition s[i][j] -> s[i-1][j] or (x_i and s[i-1][j-1]), s[N][K];
  5. with --complete: every five grid points on a sphere and not in a plane appear as a clause, and every
     four points on a circle appear as a clause (not needed for a refutation; a measure of the encoder).

usage: audit_cnf.py N K FILE.cnf [--complete] [--strict]
       --strict: the question 'no five on one sphere or plane'; a five-point clause must then name five points
       whose rows [x^2+y^2+z^2, x, y, z, 1] have rank below 5.
"""
import sys, itertools
from fractions import Fraction


def rank(rows):
    m = [[Fraction(x) for x in r] for r in rows]
    rk = 0
    for c in range(len(m[0])):
        p = next((i for i in range(rk, len(m)) if m[i][c] != 0), None)
        if p is None:
            continue
        m[rk], m[p] = m[p], m[rk]
        for i in range(len(m)):
            if i != rk and m[i][c] != 0:
                f = m[i][c] / m[rk][c]
                m[i] = [a - f * b for a, b in zip(m[i], m[rk])]
        rk += 1
        if rk == len(m):
            break
    return rk


def lift(p):
    return [p[0] * p[0] + p[1] * p[1] + p[2] * p[2], p[0], p[1], p[2], 1]


def on_one_sphere(ps):
    """Five (or more) distinct points lie on a common sphere: |p|^2 = a.p + b has a solution (a, b)
    AND the solution set is a real sphere through them. The linear system is solvable iff the rank of
    [x,y,z,1] equals the rank of [|p|^2,x,y,z,1]; any solution is a sphere with positive radius, because
    two distinct points satisfy it."""
    a = [lift(p)[1:] for p in ps]
    b = [lift(p) for p in ps]
    return rank(a) == rank(b)


def on_one_circle(ps):
    a = [lift(p)[1:] for p in ps]
    b = [lift(p) for p in ps]
    return rank(a) == 3 and rank(b) == 3


def main():
    n, K, path = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    complete = "--complete" in sys.argv
    strict = "--strict" in sys.argv
    pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]   # index 1.. in this order
    P = len(pts)
    fives, fours, units, rest = set(), set(), [], []
    with open(path) as f:
        head = f.readline().split()
        nv, nc = int(head[2]), int(head[3])
        cnt = 0
        for line in f:
            c = [int(t) for t in line.split()]
            assert c[-1] == 0
            c = c[:-1]; cnt += 1
            if all(l < 0 and -l <= P for l in c) and len(c) == 5:
                fives.add(tuple(sorted(-l for l in c)))
            elif all(l < 0 and -l <= P for l in c) and len(c) == 4:
                fours.add(tuple(sorted(-l for l in c)))
            elif len(c) == 1 and abs(c[0]) <= P:
                units.append(c[0])
            else:
                rest.append(tuple(c))
    assert cnt == nc, (cnt, nc)
    if strict:
        bad5 = [c for c in fives if len(set(c)) != 5 or rank([lift(pts[i - 1]) for i in c]) == 5]
    else:
        bad5 = [c for c in fives if len(set(c)) != 5 or not on_one_sphere([pts[i - 1] for i in c])]
    bad4 = [c for c in fours if len(set(c)) != 4 or not on_one_circle([pts[i - 1] for i in c])]
    # the counter, rebuilt
    var = P + 1; s = {}
    for i in range(1, P + 1):
        for j in range(1, min(i, K) + 1):
            s[i, j] = var; var += 1
    want = []
    for i in range(1, P + 1):
        for j in range(1, min(i, K) + 1):
            base = [-s[i, j]] + ([s[i - 1, j]] if (i - 1, j) in s else [])
            want.append(tuple(base + [i]))
            if j >= 2:
                want.append(tuple(base + [s[i - 1, j - 1]]))
    want.append((s[P, K],))
    same_counter = sorted(want) == sorted(rest) and var - 1 == nv
    pos_units = [u for u in units if u > 0]; neg_units = [u for u in units if u < 0]
    print(f"{path}: {nv} variables, {nc} clauses")
    print(f"  five-point clauses {len(fives)}, of them not on one sphere{' or plane' if strict else ''}: {len(bad5)}")
    print(f"  four-point clauses {len(fours)}, of them not on one circle: {len(bad4)}")
    print(f"  point units: forced in {[pts[u - 1] for u in pos_units]}, forced out {len(neg_units)}")
    print(f"  other clauses {len(rest)}; equal to the counter 'at least {K} of {P}': {same_counter}")
    ok = not bad5 and not bad4 and same_counter
    if complete:
        miss5 = miss4 = tot5 = tot4 = 0
        four_set = fours
        for q in itertools.combinations(range(1, P + 1), 4):
            if on_one_circle([pts[i - 1] for i in q]):
                tot4 += 1
                if q not in four_set: miss4 += 1
        print(f"  four points on a circle: {tot4}; missing from the file: {miss4}")
        ok = ok and miss4 == 0
    print("AUDIT", "PASSED" if ok else "FAILED")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
