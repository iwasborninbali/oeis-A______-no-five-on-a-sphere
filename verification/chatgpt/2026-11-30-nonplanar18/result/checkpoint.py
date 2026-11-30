#!/usr/bin/env python3
"""Rebuild the N5 continuation ledger from the old checkpoint and full part logs."""
import argparse
import csv
import pathlib
import re
from continue_search import maps, canonical, expand, label

ROOT = pathlib.Path(__file__).resolve().parent
PART = re.compile(r'^PART (\d+(?::\d+)*) EXHAUSTED nodes=(\d+)$')
COUNTS = re.compile(r'^COUNTS part=(\d+(?::\d+)*) solutions=(\d+) weighted=(\d+) ms=(\d+)$')

def prefix(s):
    return tuple(map(int,s.split(':')))

def audit(parts):
    """All canonical prefix cases exactly once: verify the prefix tree."""
    g = maps(5)
    leaf = set(parts)
    assert len(leaf)==len(parts)
    internal = {p[:i] for p in leaf for i in range(len(p))}
    assert not (leaf & internal), 'overlapping prefix regions'
    for p in internal:
        children={q for q in leaf|internal if len(q)==len(p)+1 and q[:-1]==p}
        want=set(expand(p,5,g)) if p else {(v,) for v in range(125) if canonical((v,),g)}
        assert children==want, (p, children-want, want-children)
    for p in leaf: assert canonical(p,g) and all(a<b for a,b in zip(p,p[1:]))

def read_completed():
    done={}
    # Only a matched PART + COUNTS pair is accepted, to record the zero/nonzero count.
    for path in sorted(ROOT.glob('g5-k18-cont*-w*.log')):
        last=None
        for line in path.read_text().splitlines():
            m=PART.fullmatch(line)
            if m:
                last=(m[1],int(m[2]));continue
            m=COUNTS.fullmatch(line)
            if m:
                assert last is not None and last[0]==m[1], (path,line)
                assert m[1] not in done, ('duplicate completed part',m[1])
                done[m[1]]=(last[1],int(m[2]),int(m[3]),int(m[4]),path.name)
                last=None
    return done

def rebuild():
    old=list(csv.DictReader((ROOT/'parts-before-cont1.tsv').open(),delimiter='\t'))
    g=maps(5);new=[]
    for r in old:
        p=prefix(r['part'])
        if r['status']=='PENDING':
            new.extend({'part':label(q),'status':'PENDING','nodes':'-'} for q in expand(p,5,g))
        else:
            assert r['status']=='EXHAUSTED'
            new.append(r)
    # Future runs may further refine individual unfinished prefixes. Each
    # refinement file contains exactly the parent IDs replaced by all children.
    for path in sorted(ROOT.glob('refine-*.txt')):
        parents=set(path.read_text().splitlines());assert parents
        found=set();out=[]
        for r in new:
            if r['part'] in parents:
                assert r['status']=='PENDING';found.add(r['part'])
                out.extend({'part':label(q),'status':'PENDING','nodes':'-'} for q in expand(prefix(r['part']),5,g))
            else:out.append(r)
        assert found==parents,(path,parents-found)
        new=out
    audit([prefix(r['part']) for r in new])
    done=read_completed();seen=set()
    for r in new:
        p=r['part']
        r.update(definition='first '+str(len(prefix(p)))+' sorted IDs = '+p,solutions='0' if r['status']=='EXHAUSTED' else '-',weighted='0' if r['status']=='EXHAUSTED' else '-',ms='-',source_log='previous checkpoint' if r['status']=='EXHAUSTED' else '-')
        if p in done:
            assert r['status']=='PENDING';seen.add(p)
            nodes,sol,wt,ms,log=done[p]
            r.update(status='EXHAUSTED' if not sol else 'FOUND',nodes=str(nodes),solutions=str(sol),weighted=str(wt),ms=str(ms),source_log=log)
    assert seen==set(done),('completed part missing from ledger',set(done)-seen)
    return sorted(new,key=lambda r:prefix(r['part']))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('mode',choices=['write','pending','summary']);a=p.parse_args()
    rows=rebuild()
    if a.mode=='write':
        import sys
        writer=csv.DictWriter(sys.stdout,fieldnames=['part','definition','status','nodes','solutions','weighted','ms','source_log'],delimiter='\t',lineterminator='\n');writer.writeheader();writer.writerows(rows)
    elif a.mode=='pending':
        for r in sorted(rows,key=lambda r:(prefix(r['part'])[-1],prefix(r['part']))):
            if r['status']=='PENDING':print(r['part'])
    else:
        from collections import Counter
        print(dict(Counter(r['status'] for r in rows)))
        print('completed nodes',sum(int(r['nodes']) for r in rows if r['nodes']!='-'))
        print('solutions',sum(int(r['solutions']) for r in rows if r['solutions']!='-'))
