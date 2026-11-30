#!/usr/bin/env python3
"""The agent's witness files checked from the definition with the guide's own functions (30 Nov 2026).
usage: check_agent_witnesses.py FILE.json ...   (the files are read as data: a JSON object kind -> n -> list of points)
Kinds: 'sphere' and 'A' (no five on one sphere), 'nonplanar-A' (the same and not in one plane), 'C' (no five on
one sphere or plane), 'circle', 'circle-line' (plane grid: no four on one circle; with -line also not on one line).
"""
import sys, json, itertools, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from audit_cnf import rank, lift, on_one_sphere

def lift2(p): return [p[0] * p[0] + p[1] * p[1], p[0], p[1], 1]

for path in sys.argv[1:]:
    data = json.load(open(path))
    for kind, byn in data.items():
        if kind in ("comment", "source"): continue
        for n, pts in byn.items():
            n = int(n); pts = [tuple(p) for p in pts]
            d = 2 if kind.startswith("circle") else 3
            assert len(set(pts)) == len(pts) and all(len(p) == d and all(type(c) is int and 0 <= c < n for c in p) for p in pts)
            bad = 0
            if d == 3:
                for five in itertools.combinations(pts, 5):
                    if kind == "C":
                        bad += rank([lift(p) for p in five]) < 5
                    else:
                        bad += on_one_sphere(five)
                planar = rank([lift(p)[1:] for p in pts]) <= 3
                extra = f"in one plane: {planar}"
                if kind == "nonplanar-A" and planar: bad += 1
            else:
                for four in itertools.combinations(pts, 4):
                    a = [lift2(p)[1:] for p in four]; b = [lift2(p) for p in four]
                    if kind == "circle-line":
                        bad += rank(b) < 4
                    else:
                        bad += rank(a) == rank(b)
                extra = ""
            print(f"{os.path.basename(path)} {kind} n={n}: {len(pts)} points {extra} -> {'ACCEPTED' if not bad else 'REJECTED'}")
