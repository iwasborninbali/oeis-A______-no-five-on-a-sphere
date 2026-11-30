#!/usr/bin/env python3
# Exact upper bound by exhaustive enumeration of integer orbit occupancies.
from collections import Counter, defaultdict
from itertools import product
import sys

def run(n,pattern_size=None):
    pts=list(product(range(n),repeat=3))
    typ=lambda p:tuple(sorted(abs(2*x-(n-1)) for x in p))
    types=sorted(set(map(typ,pts)));d=len(types);ids=[types.index(typ(p)) for p in pts];sizes=Counter(ids)
    cap=[min(4,sizes[j]) for j in range(d)]
    rows={}
    def add(ind,b):
        c=Counter(ids[i] for i in ind);a=tuple(48*c[j]//sizes[j] for j in range(d));rows[a]=min(rows.get(a,48*b),48*b)
    for c in product(range(-2,2*n+1),repeat=3):
        if not c[0]<=c[1]<=c[2]<=n-1:continue
        sh=defaultdict(list)
        for i,p in enumerate(pts):sh[sum((2*x-y)**2 for x,y in zip(p,c))].append(i)
        for ind in sh.values():
            if len(ind)>4:add(ind,4)
    # Smaller grid bounds already proved by search.cpp (uniform coordinate dilation).
    for side,b in [(2,4),(3,9),(4,12)]:
        for step in range(1,(n-1)//(side-1)+1):
            for corner in product(range(n-(side-1)*step),repeat=3):
                ind=[i for i,p in enumerate(pts) if all(0<=x-y<=(side-1)*step and (x-y)%step==0 for x,y in zip(p,corner))]
                add(ind,b)
    # Orbit counts are small: every orbit is on one central sphere (or singleton).
    # Select most restrictive rows first for speed; every discarded vector violates a row.
    constraints=sorted(rows.items(),key=lambda row:sum(a*c for a,c in zip(row[0],cap))-row[1],reverse=True)
    upper=0;witness=None;tested=0;total=0
    for x in product(*(range(c+1) for c in cap)):
        total+=1;s=sum(x)
        if pattern_size is not None:
            if s!=pattern_size:continue
        elif s<=upper:continue
        tested+=1
        if all(sum(a*t for a,t in zip(coef,x))<=rhs for coef,rhs in constraints):
            upper=s;witness=x
            if pattern_size is not None:print(*x)
    print('n',n,'types',types,'caps',cap,'constraints',len(rows),'vectors',total,'tested',tested,'upper',upper,'feasible orbit vector',witness,flush=True,file=sys.stderr if pattern_size is not None else sys.stdout)
if len(sys.argv)==4 and sys.argv[2]=="--patterns":run(int(sys.argv[1]),int(sys.argv[3]))
else:
    for n in map(int,sys.argv[1:]):run(n)
