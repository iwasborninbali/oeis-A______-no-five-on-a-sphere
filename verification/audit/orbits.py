#!/usr/bin/env python3
"""The orbit facts behind the symmetry assumption of split4.py --fix, by computation (30 Nov 2026).

usage: orbits.py N K x,y,z
Prints the orbits of the grid {0..N-1}^3 under the 48 symmetries of the cube (coordinate permutations and
reflections t -> N-1-t), checks that each orbit lies on one sphere about the centre, and says whether an
admissible set of K points must meet the orbit of the point (x,y,z): K > 4 * (number of orbits - 1).
"""
import sys, itertools
from fractions import Fraction

n, K = int(sys.argv[1]), int(sys.argv[2]); fixed = tuple(int(t) for t in sys.argv[3].split(","))
pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]
syms = [(perm, flips) for perm in itertools.permutations(range(3)) for flips in itertools.product((0, 1), repeat=3)]
def act(g, p):
    perm, flips = g
    q = [p[perm[i]] for i in range(3)]
    return tuple(n - 1 - q[i] if flips[i] else q[i] for i in range(3))
assert len(syms) == 48 and all(sorted(act(g, p) for p in pts) == sorted(pts) for g in syms)
left, orbits = set(pts), []
while left:
    p = min(left); o = {act(g, p) for g in syms}; orbits.append(sorted(o)); left -= o
c = Fraction(n - 1, 2); ok = True
for o in orbits:
    d = {sum((Fraction(t) - c) ** 2 for t in p) for p in o}
    ok = ok and len(d) == 1
    print(f"orbit of {o[0]}: {len(o)} points, squared distances to the centre: {sorted(map(str, d))}")
m = len(orbits)
need = K > 4 * (m - 1)
print(f"{m} orbits, each on one sphere about the centre: {ok}; K = {K} > 4 * {m - 1} = {4 * (m - 1)}: {need}")
print(f"the point {fixed} lies in an orbit of {next(len(o) for o in orbits if fixed in o)} points")
print("ASSUMPTION", "ALLOWED" if ok and need else "NOT SHOWN")
