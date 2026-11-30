#!/usr/bin/env python3
"""Check a set of grid points from the definition (30 Nov 2026); shares no code with the encoders.

usage: check_witness.py N SOLVER-OUTPUT [--strict]
Reads the model ("v" lines) of a SAT solver for a question written by spheres.py or split4.py, takes the true
variables 1..N^3 as points (variable i+1 is the i-th triple of {0..N-1}^3 in lexicographic order), and tests
every five of them: not on one sphere; with --strict also not in one plane (then the 5x5 matrix with rows
[x^2+y^2+z^2, x, y, z, 1] must have rank 5). Prints the points and whether the set lies in a plane.
"""
import sys, itertools, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from audit_cnf import rank, lift, on_one_sphere

n = int(sys.argv[1]); strict = "--strict" in sys.argv
pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]
lits = []
for line in open(sys.argv[2]):
    if line.startswith("v "):
        lits += [int(t) for t in line.split()[1:]]
chosen = [pts[l - 1] for l in lits if 0 < l <= len(pts)]
assert len(set(chosen)) == len(chosen)
bad = 0
for five in itertools.combinations(chosen, 5):
    if strict:
        if rank([lift(p) for p in five]) < 5: bad += 1
    elif on_one_sphere(five):
        bad += 1
planar = rank([lift(p)[1:] for p in chosen]) <= 3
print(f"n={n}: {len(chosen)} points, in one plane: {planar}; fives tested {sum(1 for _ in itertools.combinations(chosen, 5))}, "
      f"forbidden fives ({'sphere or plane' if strict else 'sphere'}): {bad}")
print("  " + " ".join("".join(map(str, p)) for p in chosen))
print("WITNESS", "ACCEPTED" if bad == 0 else "REJECTED")
