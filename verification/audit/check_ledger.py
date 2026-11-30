#!/usr/bin/env python3
"""The guide's own check of a ledger of search parts given as prefixes (30 Nov 2026); no code of the agents.

usage: check_ledger.py N PARTS.tsv
PARTS.tsv: tab-separated with a header; column "part" is a prefix "a", "a:b" or "a:b:c" of point numbers
(x*N*N + y*N + z), column "status" the status. A prefix is canonical when no symmetry of the cube maps it to a smaller sorted tuple. Checks:
every listed part is canonical and EXHAUSTED; no part is a prefix of another; and the parts cover every canonical
set: every canonical one-point prefix is a part or has all its canonical two-point extensions as parts or, in
turn, all of their canonical three-point extensions as parts.
"""
import sys, itertools
n = int(sys.argv[1]); N = n ** 3
pts = [(x, y, z) for x in range(n) for y in range(n) for z in range(n)]
num = {p: i for i, p in enumerate(pts)}
syms = []
for perm in itertools.permutations(range(3)):
    for fl in itertools.product((0, 1), repeat=3):
        syms.append([num[tuple(n - 1 - p[perm[i]] if fl[i] else p[perm[i]] for i in range(3))] for p in pts])
assert len({tuple(g) for g in syms}) == 48
def canonical(pre):
    return all(tuple(sorted(g[v] for v in pre)) >= pre for g in syms)
rows = [l.rstrip("\n").split("\t") for l in open(sys.argv[2])]
head, rows = rows[0], rows[1:]
cp, cs = head.index("part"), head.index("status")
parts = {tuple(int(t) for t in r[cp].split(":")): r[cs] for r in rows}
assert len(parts) == len(rows), "a part is listed twice"
bad = [p for p, s in parts.items() if s != "EXHAUSTED" or not canonical(p) or list(p) != sorted(set(p))]
S = set(parts)
nested = [p for p in S for k in range(1, len(p)) if p[:k] in S]
missing = []
def cover(pre):
    if pre in S: return
    if len(pre) == 3: missing.append(pre); return
    for v in range(pre[-1] + 1, N):
        if canonical(pre + (v,)): cover(pre + (v,))
singles = [(a,) for a in range(N) if canonical((a,))]
for s in singles: cover(s)
by = {k: sum(1 for p in S if len(p) == k) for k in (1, 2, 3)}
print(f"parts {len(S)} (one point {by[1]}, two {by[2]}, three {by[3]}); canonical one-point prefixes {len(singles)}")
print(f"not canonical or not exhausted: {len(bad)}; nested: {len(nested)}; canonical prefixes not covered: {len(missing)}")
print("LEDGER", "COMPLETE" if not bad and not nested and not missing else "INCOMPLETE")
