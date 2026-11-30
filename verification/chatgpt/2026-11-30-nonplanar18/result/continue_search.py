#!/usr/bin/env python3
"""Generate and run disjoint canonical prefixes; read only our checkpoint."""
import argparse
import csv
import itertools
import pathlib
import queue
import signal
import subprocess
import threading
import time

ROOT = pathlib.Path(__file__).resolve().parent

def maps(n):
    pts = list(itertools.product(range(n), repeat=3))
    return [tuple(sum((n-1-p[perm[i]] if f[i] else p[perm[i]])*n**(2-i)
                      for i in range(3)) for p in pts)
            for perm in itertools.permutations(range(3))
            for f in itertools.product((0,1), repeat=3)]

def canonical(prefix, transformations):
    return all(tuple(sorted(g[v] for v in prefix)) >= prefix for g in transformations)

def expand(prefix, n, transformations):
    return [prefix+(v,) for v in range(prefix[-1]+1,n**3)
            if canonical(prefix+(v,),transformations)]

def label(prefix):
    return ':'.join(map(str,prefix))

def generate():
    with (ROOT/'parts.tsv').open() as f:
        old = list(csv.DictReader(f, delimiter='\t'))
    g = maps(5)
    assert len(set(g)) == 48
    out = []
    for row in old:
        p = tuple(map(int,row['part'].split(':')))
        assert canonical(p,g)
        if row['status']=='PENDING':
            out.extend(expand(p,5,g))
    # Most expensive first: lower third IDs usually have larger candidate pools.
    out.sort(key=lambda p:(p[-1],p[0],p[1]))
    assert len(set(out))==len(out)
    for p in out: print(label(p))

def run(n, k, sym, workers, prefixfile, tag, budget):
    prefixes = pathlib.Path(prefixfile).read_text().splitlines()
    assert len(set(prefixes)) == len(prefixes)
    tasks = queue.Queue()
    for p in prefixes: tasks.put(p)
    stop = threading.Event()
    lock = threading.Lock()
    processes = []
    errors = []
    start = time.monotonic()
    def halt(*_): stop.set()
    signal.signal(signal.SIGTERM,halt)
    signal.signal(signal.SIGINT,halt)
    def worker(i):
        path = ROOT/f'{tag}-w{i}.log'
        try:
            with path.open('w', buffering=1) as log:
                cmd=[str(ROOT.parent/'search_prefix'),str(n),str(k),str(sym)]
                log.write('COMMAND '+' '.join(cmd)+'\n')
                p=subprocess.Popen(cmd, stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,bufsize=1)
                with lock: processes.append(p)
                while not stop.is_set():
                    try: pref=tasks.get_nowait()
                    except queue.Empty: break
                    log.write('START '+pref+'\n')
                    p.stdin.write(pref+'\n');p.stdin.flush()
                    while True:
                        line=p.stdout.readline()
                        if not line:
                            if not stop.is_set(): raise RuntimeError(f'worker {i} EOF on {pref}')
                            break
                        log.write(line)
                        if line.startswith('COUNTS part='+pref+' '): break
                    if stop.is_set(): break
                if p.poll() is None:
                    p.stdin.close()
                    for line in p.stdout: log.write(line)
                rc=p.wait();log.write(f'EXIT {rc} wall_s={time.monotonic()-start:.3f}\n')
                if rc and not stop.is_set(): raise RuntimeError(f'worker {i} exit {rc}')
        except Exception as e:
            with lock: errors.append(repr(e))
            stop.set()
    threads=[threading.Thread(target=worker,args=(i,)) for i in range(workers)]
    for t in threads:t.start()
    while any(t.is_alive() for t in threads):
        if time.monotonic()-start>=budget or stop.is_set():
            stop.set()
            with lock:
                for p in processes:
                    if p.poll() is None:p.terminate()
            break
        time.sleep(0.25)
    for t in threads:t.join()
    if errors: raise RuntimeError(errors)

if __name__=='__main__':
    p=argparse.ArgumentParser();sub=p.add_subparsers(dest='mode',required=True)
    sub.add_parser('generate');r=sub.add_parser('run')
    for a in ('n','k','sym','workers'):r.add_argument(a,type=int)
    r.add_argument('prefixfile');r.add_argument('tag');r.add_argument('budget',type=float)
    a=p.parse_args()
    if a.mode=='generate':generate()
    else:run(a.n,a.k,a.sym,a.workers,a.prefixfile,a.tag,a.budget)
