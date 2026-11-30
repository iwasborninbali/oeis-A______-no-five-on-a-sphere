#!/usr/bin/env python3
# Separately implemented integer determinant and rank checker, from the definition.
import itertools as it
import json,sys
from math import gcd

def rank(a):
    a=[list(r) for r in a];r=0
    for j in range(len(a[0])):
        t=next((i for i in range(r,len(a)) if a[i][j]),None)
        if t is None:continue
        a[r],a[t]=a[t],a[r]
        for i in range(r+1,len(a)):
            x,y=a[r][j],a[i][j]; row=[x*v-y*u for u,v in zip(a[r],a[i])];g=gcd(*row)
            a[i]=[v//g for v in row] if g else row
        r+=1
        if r==len(a):break
    return r

def forbidden(pts, strict):
    q=pts[0];a=[[x-y for x,y in zip(p,q)] for p in pts[1:]]
    lifted=[r+[sum(x*x-y*y for x,y in zip(p,q))] for r,p in zip(a,pts[1:])]
    return rank(lifted)<len(pts)-1 if strict else rank(a)==rank(lifted)

def check(kind,n,pts):
    d=2 if kind.startswith('circle') else 3
    strict=kind in ('circle-line','C')
    assert len(pts)==len(set(map(tuple,pts)))
    assert all(len(p)==d and all(type(x)==int and 0<=x<n for x in p) for p in pts)
    count=0
    for q in it.combinations(pts,d+2):
        assert not forbidden(q,strict),(kind,n,q)
        count+=1
    if kind=='nonplanar-A':
        assert rank([[x-y for x,y in zip(p,pts[0])] for p in pts[1:]])==3
    print(kind,n,len(pts),count,'PASS')

if __name__=='__main__':
    for kind,ns in json.load(open(sys.argv[1])).items():
        for n,pts in ns.items():check(kind,int(n),pts)
