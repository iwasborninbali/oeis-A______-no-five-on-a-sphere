#!/usr/bin/env python3
"""Independent exact definition checker: integer row elimination on every five."""
import itertools
import math
import re
import sys


def rank(rows):
    a = [list(row) for row in rows]
    r = 0
    for col in range(len(a[0])):
        pivot = next((i for i in range(r, len(a)) if a[i][col]), None)
        if pivot is None:
            continue
        a[r], a[pivot] = a[pivot], a[r]
        for i in range(r + 1, len(a)):
            if a[i][col]:
                x, y = a[r][col], a[i][col]
                a[i] = [x * u - y * v for u, v in zip(a[i], a[r])]
                g = math.gcd(*a[i])
                if g:
                    a[i] = [u // g for u in a[i]]
        r += 1
        if r == len(a):
            break
    return r


def check(n, points):
    assert len(set(points)) == len(points)
    assert all(len(p) == 3 and all(0 <= v < n for v in p) for p in points)
    assert rank([(*p, 1) for p in points]) == 4, 'planar'
    count = 0
    for five in itertools.combinations(points, 5):
        # Sphere: 2*c.p + b = |p|^2. A consistent system has
        # a real center; distinct points imply a positive finite radius.
        rows = [(*[2 * v for v in p], 1, sum(v*v for v in p)) for p in five]
        assert rank([row[:-1] for row in rows]) < rank(rows), ('cospherical', five)
        count += 1
    return count


if __name__ == '__main__':
    for path in sys.argv[1:]:
        n = int(re.search(r'g(\d+)-', path).group(1))
        for i, line in enumerate(open(path), 1):
            if line.startswith('WITNESS') or (line.startswith('PART ') and ' FOUND' in line):
                pts = [tuple(map(int, x)) for x in re.findall(r'\((\d+),(\d+),(\d+)\)', line)]
                print(f'{path}:{i} n={n} size={len(pts)} five_subsets={check(n, pts)} PASS')
