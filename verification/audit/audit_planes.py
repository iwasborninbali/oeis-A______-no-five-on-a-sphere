#!/usr/bin/env python3
"""Audit of the planar questions B_i written by split4.py, sharing no code with it (30 Nov 2026).

For every B_i.cnf: the points not forced out form exactly one whole plane section of the grid; the five-point
clauses are five points on one circle; nothing else but the counter 'at least K'. Then: the plane sections
met in the files are all the plane sections of the grid with at least K points, found here by brute force
over integer plane equations a x + b y + c z = d.

usage: audit_planes.py N K DIR
"""
import sys, glob, os, itertools
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from audit_cnf import rank, lift, on_one_sphere


def main():
    n, K, d = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]
    P = len(pts)
    # all plane sections with at least K points: a plane through three grid points has a normal with
    # entries bounded by 2 (n-1)^2 in absolute value; enumerate sections directly from point triples
    sections = set()
    for a, b, c in itertools.combinations(range(P), 3):
        p, q, r = pts[a], pts[b], pts[c]
        u = [q[i] - p[i] for i in range(3)]; v = [r[i] - p[i] for i in range(3)]
        nrm = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        if nrm == (0, 0, 0):
            continue
        dd = sum(nrm[i] * p[i] for i in range(3))
        sec = frozenset(i + 1 for i, t in enumerate(pts) if sum(nrm[j] * t[j] for j in range(3)) == dd)
        if len(sec) >= K:
            sections.add(sec)
    seen = set(); ok = True
    for path in sorted(glob.glob(os.path.join(d, "B_*.cnf"))):
        fives, out, rest = set(), set(), []
        with open(path) as f:
            head = f.readline().split(); nv, nc = int(head[2]), int(head[3]); cnt = 0
            for line in f:
                c = [int(t) for t in line.split()][:-1]; cnt += 1
                if len(c) == 5 and all(l < 0 and -l <= P for l in c):
                    fives.add(tuple(sorted(-l for l in c)))
                elif len(c) == 1 and c[0] < 0 and -c[0] <= P:
                    out.add(-c[0])
                else:
                    rest.append(tuple(c))
        assert cnt == nc
        allowed = frozenset(range(1, P + 1)) - out
        bad5 = [c for c in fives if len(set(c)) != 5 or not on_one_sphere([pts[i - 1] for i in c])
                or rank([lift(pts[i - 1])[1:] for i in c]) != 3]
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
        good = allowed in sections and not bad5 and sorted(want) == sorted(rest) and var - 1 == nv
        ok = ok and good; seen.add(allowed)
        print(f"{os.path.basename(path)}: allowed {len(allowed)} points, a whole plane section: {allowed in sections}; "
              f"five-point clauses {len(fives)}, not on one circle: {len(bad5)}; counter exact: {sorted(want) == sorted(rest)}")
    print(f"plane sections with at least {K} points, by brute force: {len(sections)}; met in the files: {len(seen)}; "
          f"the same sets: {seen == sections}")
    ok = ok and seen == sections
    print("AUDIT", "PASSED" if ok else "FAILED")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
