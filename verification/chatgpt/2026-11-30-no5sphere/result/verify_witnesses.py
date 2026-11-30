#!/usr/bin/env python3
# Independent rank-consistency witness checker. No stored forbidden configurations.
import json
from itertools import combinations
from math import gcd

def rank(a):
    a=[list(r) for r in a];r=0
    for j in range(len(a[0])):
        t=next((i for i in range(r,len(a)) if a[i][j]),None)
        if t is None:continue
        a[r],a[t]=a[t],a[r]
        for i in range(r+1,len(a)):
            x,y=a[r][j],a[i][j]
            row=[x*v-y*u for u,v in zip(a[r],a[i])]
            g=gcd(*row)
            a[i]=[v//g for v in row] if g else row
        r+=1
        if r==len(a):break
    return r

def cospherical(p):
    q=p[0];a=[[x-y for x,y in zip(t,q)] for t in p[1:]]
    b=[sum(x*x-y*y for x,y in zip(t,q)) for t in p[1:]]
    return rank(a)==rank([r+[v] for r,v in zip(a,b)])

for kind,ws in json.load(open('witnesses.json')).items():
    d=3 if kind=='sphere' else 2
    for n,pts in ws.items():
        n=int(n);pts=list(map(tuple,pts));assert len(set(pts))==len(pts)
        assert all(len(p)==d and all(type(x)==int and 0<=x<n for x in p) for p in pts)
        count=0
        for q in combinations(pts,d+2):
            assert not cospherical(q),(kind,n,q)
            count+=1
        print(kind,n,'size',len(pts),'checked subsets',count,'PASS')
