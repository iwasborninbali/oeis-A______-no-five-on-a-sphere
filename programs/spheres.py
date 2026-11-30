#!/usr/bin/env python3
"""The guide's own check of "no five points of the grid on a common sphere" (30 Nov 2026), written from the
definition, sharing nothing with the agent's programs.

For a grid {0..n-1}^3: every sphere of positive finite radius that holds at least five grid points is found (each
is determined by four of its points that are not coplanar), and the condition is "at most four chosen points on
each such sphere". Five coplanar points on a circle are covered: a circle and any grid point outside its plane lie
on such a sphere. Exact arithmetic (fractions).

usage: spheres.py N K OUT.cnf     writes a CNF saying "a set of K points with no five on a sphere exists"
       spheres.py N --strict K OUT.cnf   the stricter problem: no five on a sphere or on a plane
"""
import sys, itertools
from fractions import Fraction


def sphere_through(p, q, r, s):
    """Centre and squared radius of the sphere through four points, or None when they are coplanar."""
    a = [[2 * (q[i] - p[i]) for i in range(3)], [2 * (r[i] - p[i]) for i in range(3)], [2 * (s[i] - p[i]) for i in range(3)]]
    b = [sum(q[i] ** 2 - p[i] ** 2 for i in range(3)), sum(r[i] ** 2 - p[i] ** 2 for i in range(3)), sum(s[i] ** 2 - p[i] ** 2 for i in range(3))]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
           + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    if det == 0:
        return None
    def repl(col):
        m = [row[:] for row in a]
        for i in range(3):
            m[i][col] = b[i]
        return (m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]))
    c = tuple(Fraction(repl(i), det) for i in range(3))
    r2 = sum((c[i] - p[i]) ** 2 for i in range(3))
    return c, r2


def families(n, strict):
    pts = list(itertools.product(range(n), repeat=3))
    idx = {p: i for i, p in enumerate(pts)}
    seen, fam = set(), []
    for quad in itertools.combinations(pts, 4):
        s = sphere_through(*quad)
        if s is None or s in seen:
            continue
        seen.add(s)
        c, r2 = s
        on = [idx[p] for p in pts if sum((c[i] - p[i]) ** 2 for i in range(3)) == r2]
        if len(on) >= 5:
            fam.append(tuple(on))
    planes = []
    if strict:
        seenp = set()
        for tri in itertools.combinations(pts, 3):
            p, q, r = tri
            u = [q[i] - p[i] for i in range(3)]; v = [r[i] - p[i] for i in range(3)]
            nrm = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
            if nrm == (0, 0, 0):
                continue
            from math import gcd
            g = gcd(gcd(abs(nrm[0]), abs(nrm[1])), abs(nrm[2]))
            nrm = tuple(x // g for x in nrm)
            if nrm < tuple(-x for x in nrm):
                nrm = tuple(-x for x in nrm)
            d = sum(nrm[i] * p[i] for i in range(3))
            if (nrm, d) in seenp:
                continue
            seenp.add((nrm, d))
            on = [idx[t] for t in pts if sum(nrm[i] * t[i] for i in range(3)) == d]
            if len(on) >= 5:
                planes.append(tuple(on))
    return pts, fam, planes


def cnf(n, k, strict, out):
    pts, fam, planes = families(n, strict)
    N = len(pts)
    clauses = set()
    for on in fam + planes:
        for five in itertools.combinations(on, 5):
            clauses.add(tuple(-(i + 1) for i in five))
    clauses = [list(c) for c in clauses]
    # at least k of the N variables: a sequential counter s[i][j] = "at least j among the first i"
    var = N
    s = [[0] * (k + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, min(i, k) + 1):
            var += 1; s[i][j] = var
    for i in range(1, N + 1):
        for j in range(1, min(i, k) + 1):
            # s[i][j] -> s[i-1][j] or (x_i and s[i-1][j-1])
            a = [-s[i][j]]
            if i - 1 >= j: a.append(s[i - 1][j])
            c1 = a + [i]
            c2 = a + ([s[i - 1][j - 1]] if j - 1 >= 1 else [])
            clauses.append(c1)
            if j - 1 >= 1: clauses.append(c2)
    clauses.append([s[N][k]])
    with open(out, "w") as f:
        f.write(f"p cnf {var} {len(clauses)}\n")
        for c in clauses:
            f.write(" ".join(map(str, c)) + " 0\n")
    print(f"n={n} strict={strict} k={k}: points {N}, spheres with >= 5 grid points {len(fam)}, planes with >= 5 {len(planes)}, "
          f"largest sphere {max(map(len, fam)) if fam else 0}, clauses {len(clauses)}, variables {var}")


if __name__ == "__main__":
    a = sys.argv[1:]
    strict = "--strict" in a
    a = [x for x in a if x != "--strict"]
    cnf(int(a[0]), int(a[1]), strict, a[2])
