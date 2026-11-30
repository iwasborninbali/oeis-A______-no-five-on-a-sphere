#!/usr/bin/env python3
"""The guide's own proof that a set of K points of the grid {0..n-1}^3 with no five on a sphere does not exist,
by two cases (30 Nov 2026). The plain question "K points, at most four on every sphere" was too hard for the
solver at n = 4, K = 13 (four hours without an answer), so the cases use one elementary lemma:

  Lemma. If four points of an admissible set lie on a circle, every point of the set lies in the plane of that
  circle. (The spheres through a circle pass through every point of space outside its plane, so the four points
  and any point outside the plane are five points on a sphere.)

  Case A, the set is not in one plane: by the lemma it has no four points on a circle. Question A: K points with
  at most four on every sphere and at most three on every circle. Sets in a plane are not excluded from the
  search; they only make the question harder to refute, never easier.
  Case B, the set lies in one plane P: then only "no five on a circle" binds it. Question B(P), for every plane P
  with at least K grid points: K points of P with at most four on every circle of P.

If A and every B(P) are unsatisfiable, no admissible set of K points exists.

usage: split4.py N K OUTDIR [--fix x,y,z] [--planar-only]
       writes OUTDIR/A.cnf and OUTDIR/B_<i>.cnf, and OUTDIR/planes.txt; with --fix also OUTDIR/A_sym.cnf, which is
       question A with the point (x,y,z) forced into the set.
       With --planar-only only the questions B(P) are written (the spheres are not enumerated).

When --fix is allowed. The 48 symmetries of the cube map spheres to spheres and circles to circles, so they map
admissible sets to admissible sets and sets outside a plane to sets outside a plane. Every orbit of grid points
under them lies on one sphere about the centre of the cube, so an admissible set has at most four points in each
orbit. If the grid has m orbits and K > 4 (m - 1), an admissible set of K points meets every orbit, and some
symmetry moves one of its points to any chosen point. For n = 4 the orbits are the 8 corners, 24 edge points,
24 face points and 8 inner points (m = 4), and K = 13 > 12: the point (0,0,1) may be forced in.
audit/orbits.py checks the orbit facts by computation.
"""
import sys, os, itertools
from fractions import Fraction
from math import gcd
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from spheres import sphere_through


def at_least(k, variables, first_free):
    """Clauses of a sequential counter: at least k of the variables are true."""
    N = len(variables); var = first_free; cl = []
    s = [[0] * (k + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, min(i, k) + 1):
            s[i][j] = var; var += 1
    for i in range(1, N + 1):
        for j in range(1, min(i, k) + 1):
            a = [-s[i][j]]
            if i - 1 >= j: a.append(s[i - 1][j])
            cl.append(a + [variables[i - 1]])
            if j - 1 >= 1: cl.append(a + [s[i - 1][j - 1]])
    cl.append([s[N][k]])
    return cl, var


def write(path, clauses, nvars):
    with open(path, "w") as f:
        f.write(f"p cnf {nvars} {len(clauses)}\n")
        for c in clauses:
            f.write(" ".join(map(str, c)) + " 0\n")


def plane_of(p, q, r):
    u = [q[i] - p[i] for i in range(3)]; v = [r[i] - p[i] for i in range(3)]
    nrm = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    if nrm == (0, 0, 0): return None
    g = gcd(gcd(abs(nrm[0]), abs(nrm[1])), abs(nrm[2])); nrm = tuple(x // g for x in nrm)
    if nrm < tuple(-x for x in nrm): nrm = tuple(-x for x in nrm)
    return nrm, sum(nrm[i] * p[i] for i in range(3))


def circle_key(p, q, r):
    """A circle in space as (its plane, its centre, its squared radius), exactly; None for collinear points."""
    pl = plane_of(p, q, r)
    if pl is None: return None
    # centre = p + a u + b v with u = q - p, v = r - p: the two perpendicular bisectors
    u = [q[i] - p[i] for i in range(3)]; v = [r[i] - p[i] for i in range(3)]
    uu = sum(x * x for x in u); vv = sum(x * x for x in v); uv = sum(u[i] * v[i] for i in range(3))
    det = uu * vv - uv * uv
    a = Fraction(vv * (uu - uv), 2 * det); b = Fraction(uu * (vv - uv), 2 * det)
    c = tuple(p[i] + a * u[i] + b * v[i] for i in range(3))
    r2 = sum((c[i] - p[i]) ** 2 for i in range(3))
    return pl, c, r2


def main():
    n, K, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    os.makedirs(out, exist_ok=True)
    pts = list(itertools.product(range(n), repeat=3)); idx = {p: i + 1 for i, p in enumerate(pts)}
    planar_only = "--planar-only" in sys.argv      # only the questions B(P); question A is not written
    # spheres with at least five grid points
    seen, spheres = set(), []
    for quad in ([] if planar_only else itertools.combinations(pts, 4)):
        s = sphere_through(*quad)
        if s is None or s in seen: continue
        seen.add(s); c, r2 = s
        on = [idx[p] for p in pts if sum((c[i] - p[i]) ** 2 for i in range(3)) == r2]
        if len(on) >= 5: spheres.append(on)
    # circles with at least four grid points, and planes
    cseen, circles, planes = set(), [], {}
    for tri in itertools.combinations(pts, 3):
        ck = circle_key(*tri)
        if ck is None: continue
        pl = ck[0]
        if pl not in planes:
            nrm, d = pl
            planes[pl] = [p for p in pts if sum(nrm[i] * p[i] for i in range(3)) == d]
        if ck in cseen: continue
        cseen.add(ck)
        _, c, r2 = ck
        on = [idx[p] for p in planes[pl] if sum((c[i] - p[i]) ** 2 for i in range(3)) == r2]
        if len(on) >= 4: circles.append((pl, on))
    # question A
    cl = set()
    for on in spheres:
        for five in itertools.combinations(on, 5): cl.add(tuple(-x for x in five))
    for _, on in circles:
        for four in itertools.combinations(on, 4): cl.add(tuple(-x for x in four))
    cl = [list(c) for c in cl]
    cnt, nv = at_least(K, list(range(1, len(pts) + 1)), len(pts) + 1)
    if not planar_only:
        write(os.path.join(out, "A.cnf"), cl + cnt, nv - 1)
    if "--fix" in sys.argv and not planar_only:
        fixed = tuple(int(t) for t in sys.argv[sys.argv.index("--fix") + 1].split(","))
        write(os.path.join(out, "A_sym.cnf"), cl + cnt + [[idx[fixed]]], nv - 1)
    # questions B(P)
    big = [pl for pl, on in planes.items() if len(on) >= K]
    with open(os.path.join(out, "planes.txt"), "w") as f:
        for i, pl in enumerate(sorted(big)):
            on = [idx[p] for p in planes[pl]]
            inpl = set(on)
            cl = set()
            for cpl, con in circles:
                if cpl == pl and len(con) >= 5:
                    for five in itertools.combinations(con, 5): cl.add(tuple(-x for x in five))
            cl = [list(c) for c in cl] + [[-x] for x in range(1, len(pts) + 1) if x not in inpl]
            cnt, nv = at_least(K, list(range(1, len(pts) + 1)), len(pts) + 1)
            write(os.path.join(out, f"B_{i}.cnf"), cl + cnt, nv - 1)
            f.write(f"{i} normal={pl[0]} d={pl[1]} points={len(on)}\n")
    print(f"n={n} K={K}: spheres {len(spheres)}, circles with >= 4 points {len(circles)}, planes {len(planes)}, "
          f"planes with >= {K} points {len(big)}")


if __name__ == "__main__":
    main()
