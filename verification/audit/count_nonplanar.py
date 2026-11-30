#!/usr/bin/env python3
"""The guide's own count of the non-planar admissible sets of a given size in a small grid (30 Nov 2026).

usage: count_nonplanar.py N K
A set outside a plane is admissible exactly when it has no four points on a circle and no five on a sphere
(the lemma). The forbidden fours and fives are found with the rank tests of audit_cnf.py (no code of the
encoders or of the agents' programs); the sets are enumerated in increasing order of points with no symmetry
reduction. Meant for N = 3 (seconds) and, with patience, N = 4.
"""
import sys, itertools, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from audit_cnf import rank, lift

n, K = int(sys.argv[1]), int(sys.argv[2])
pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]; P = len(pts)
L = [lift(p) for p in pts]
# ban3[(a,b,c)] = mask of d > c making a,b,c,d concyclic; ban4[(a,b,c,d)] = mask of e > d on the sphere of a,b,c,d
ban3, ban4 = {}, {}
for q in itertools.combinations(range(P), 4):
    rows = [L[i] for i in q]
    ra = rank([r[1:] for r in rows])
    if ra == 3 and rank(rows) == 3:                       # four on one circle
        ban3[q[:3]] = ban3.get(q[:3], 0) | (1 << q[3])
    elif ra == 4:                                          # not coplanar: the unique sphere
        m = 0
        for e in range(q[3] + 1, P):
            if rank(rows + [L[e]]) == 4: m |= 1 << e
        if m: ban4[q] = m
count = 0
def planar(sel):
    return rank([L[i][1:] for i in sel]) <= 3
def dfs(sel, cand):
    global count
    if len(sel) == K:
        if not planar(sel): count += 1
        return
    c = cand
    while c:
        v = (c & -c).bit_length() - 1; c &= c - 1
        if len(sel) + 1 + bin(c).count("1") < K: break
        nxt = c
        for t in itertools.combinations(sel, 2):
            nxt &= ~ban3.get((t[0], t[1], v), 0)
        for t in itertools.combinations(sel, 3):
            nxt &= ~ban4.get((t[0], t[1], t[2], v), 0)
        dfs(sel + [v], nxt)
dfs([], (1 << P) - 1)
print(f"n={n}: non-planar admissible sets of {K} points: {count}")
