# Independent recount, 2026-11-30 - COMPLETE computation

## Final continuation result (supersedes the historical checkpoint below)

N3 and N4 confirmed, and N5 confirmed: no non-planar admissible set of 18 points in G5. The 15-point G5 witness remains valid. By retaining an affine basis of four points, any larger non-planar admissible set would contain a non-planar admissible 18-point subset; hence the non-planar maximum of G5 is at most 17 and at least 15. Sizes 16 and 17 were not investigated. This is a completed independent exhaustive computation, not a human-reviewed certificate; the guide's independent reading/rerun under section 4a is outstanding. No other lab source was read, no web or literature search was performed. The original geometry and separate witness checker are unchanged.

### Final partition and coverage proof

The previous 86 completed leaves (8 singletons and 78 pairs) are retained. The 22 pending pairs were each replaced by all canonical sorted three-point prefixes extending that pair, 1867 new leaves in total. Part IDs specify the exact first one, two or three sorted IDs, with ID=25*x+5*y+z. For any canonical full 18-set, all its sorted prefixes are canonical by the prefix lemma proved below. Start at the empty prefix and follow the successive IDs of that set. At every internal prefix the ledger's children are exactly all its one-point canonical extensions; it therefore reaches a leaf in the ledger. Conversely, different leaves are prefix-incomparable, so no sorted 18-set belongs to two leaves. This proves that every canonical case is covered exactly once. checkpoint.py reconstructs this prefix tree, checks every child set independently by direct coordinate permutations/reflections, checks that leaves are canonical, and rejects duplicate completed parts. The audit passed. It also checks each new completion has both a PART and COUNTS line. All 1953 leaves have status EXHAUSTED, nodes recorded, zero solutions and zero weighted solutions; parts.tsv specifies every region and its source. The historical ledger is parts-before-cont1.tsv; n5-triple-parts.txt is the actual new input list. The original interrupted first-point runs and the separate duplicate benchmark are not counted. No incomplete part remains.

| Region | Completed leaves | DFS calls |
|---|---:|---:|
| Previous completed regions | 86 | 73232612 |
| Continuation (all 22 previous pending pairs) | 1867 | 390787848 |
| Total | 1953 | 464020460 |

Four workers completed 508, 380, 588, 391 new leaves respectively; each exited normally, reported TOTAL solutions=0 weighted=0, and had no WITNESS lines. The driver took 376.23 wall seconds, 1426.48 user seconds, 6.66 system seconds, with four workers on the same machine and compiler as below. The per-part elapsed times are recorded in the four raw logs and in parts.tsv. Node counts count DFS calls, including immediate prunes, and reflect the engine used in each region. They are not counts of individual 18-sets.

### Continuation implementation and additional pruning proofs

search_prefix.cpp includes search.cpp, preserving its exact geometry, graph updates, increasing-ID branching, canonical prefix test, final nonplanarity test and coloring bound. It initializes a fixed prefix by replaying the graph update for each successive point, so all feasible completions are present; failure of this initialization means an already forbidden prefix. It skips only subtrees failing the original necessary tests or the following additional necessary tests:

1. Cached symmetry images: at depth d, images[d][g] is the bitmask of g(P) for the selected prefix P. On choosing v, OR the bit for g(v) and apply exactly the original smallest-differing-bit comparison. On a successful extension all 48 entries of the next row are initialized. Caching changes no mathematical test.
2. Canonical candidate filter: for canonical P and a cube symmetry g, let j be the first differing ID of P and g(P), or last(P)+1 if equal. If they differ, j belongs to P, not g(P). All original future IDs exceed last(P). A candidate v whose image g(v) is less than j must be absent from g(P), since v is outside P and g is injective; because the earlier entries of P and g(P) agree, g(v) is absent from P as well. In any full extension containing v, some transformed-only point then precedes the first possible original-only difference, making the full set noncanonical. If g(v)=j and the next differing ID k is at most last(P) and belongs to g(P) only, the first original-only difference is filled and the transformed-only point at k cannot be repaired by adding original points; any extra transformed point before k only strengthens the contradiction. Both cases are safe deletions. When g(P)=P the same first rule removes any newly transformed point at or below last(P). This proves the filter cannot delete a point of any canonical completion. The inverse-prefix bitmasks implement exactly these exclusions.
3. Clique-degree pruning: if need more points are required, any valid extension is a clique of size need in the current compatibility graph. A candidate with fewer than need-1 neighbors among remaining candidates cannot be in such a clique. Delete it and repeat; induction shows no member of a possible clique is removed. If need<=1 this test does nothing. The original cardinality and greedy-coloring tests remain in force.

The optional search_clique.cpp benchmark replaces greedy coloring by a recursively branched clique decision on the pair graph. At each recursive call it partitions vertices into independent classes and lists them in class order. Any clique in the remaining ordered prefix has at most its number of classes. Branch from the last vertex and recurse only on its earlier neighbors; every clique is covered at its greatest ordered vertex. Return false only on exhaustion or an insufficient cardinality/color bound; a 128-node budget returns true (possibly exists), never a rejection. It reproduced both control counts and exhausted 0:2:9 in 21812 ms versus 47761 ms for search_prefix.cpp. It was not used for any additional counted N5 region; the main continuation finished before a switch was needed.

### Additional controls

| Engine | n | k | symmetry | solutions | weighted | wall s |
|---|---:|---:|---|---:|---:|---:|
| search_prefix | 3 | 8 | off | 984 | 984 | 0.02 |
| search_prefix | 3 | 8 | on | 22 | 984 | 0.02 |
| search_prefix | 3 | 9 | on | 0 | 0 | 0.01 |
| search_prefix | 4 | 11 | off | 24288 | 24288 | 16.39 |
| search_prefix | 4 | 11 | on | 506 | 24288 | 2.30 |
| search_prefix | 4 | 12 | on | 0 | 0 | 0.99 |
| search_clique | 3 | 8 | on | 22 | 984 | 0.01 |
| search_clique | 4 | 11 | on | 506 | 24288 | 2.05 |

All 35 additional printed witness records passed the unchanged separate integer-rank checker (checker-cont.log, checker-cont-s0.log, checker-clique.log). The original control logs and their checker outputs are retained. The separate checker verifies witnesses, not the exhaustive search itself.

### Continuation replay and audit

The original checkpoint passed sha256sum -c MANIFEST.sha256 before any modification. The first compilation and control trial were repeated with logs. Commands below were run from /mnt/data/nonplanar unless a cd is indicated; control commands shown with their logged filenames. The 750-second budget was not reached, and all four worker processes exited normally.

```
g++ -std=c++17 -O3 -march=native -Wall -Wextra result/search_prefix.cpp -o search_prefix
python result/continue_search.py generate > result/n5-triple-parts.txt
cp result/parts.tsv result/parts-before-cont1.tsv
/usr/bin/time -p python result/continue_search.py run 5 18 1 4 result/n5-triple-parts.txt g5-k18-cont1 750 > result/g5-k18-cont1-driver.log 2>&1
# The preceding driver was launched with nohup and four worker processes during this turn.
/usr/bin/time -p bash -c "printf '0\n1\n4\n13\n' | ./search_prefix 3 8 1" > result/g3-k8-cont-control.log 2>&1
/usr/bin/time -p bash -c "printf '0\n1\n5\n21\n' | ./search_prefix 4 11 1" > result/g4-k11-cont-control.log 2>&1
g++ -std=c++17 -O3 -march=native -Wall -Wextra result/search_clique.cpp -o search_clique
/usr/bin/time -p bash -c "printf '0\n1\n4\n13\n' | ./search_clique 3 8 1" > result/g3-k8-clique-control.log 2>&1
/usr/bin/time -p bash -c "printf '0\n1\n5\n21\n' | ./search_clique 4 11 1" > result/g4-k11-clique-control.log 2>&1
/usr/bin/time -p bash -c "printf '0:2:9\n' | ./search_clique 5 18 1" > result/g5-k18-clique-benchmark.log 2>&1
# Four additional controls launched concurrently after N5 finished:
/usr/bin/time -p bash -c 'seq 0 26 | ./search_prefix 3 8 0' > result/g3-k8-cont-s0.log 2>&1
/usr/bin/time -p bash -c 'seq 0 63 | ./search_prefix 4 11 0' > result/g4-k11-cont-s0.log 2>&1
/usr/bin/time -p bash -c "printf '0\n1\n4\n13\n' | ./search_prefix 3 9 1" > result/g3-k9-cont-s1.log 2>&1
/usr/bin/time -p bash -c "printf '0\n1\n5\n21\n' | ./search_prefix 4 12 1" > result/g4-k12-cont-s1.log 2>&1
python result/checkpoint.py write > result/parts.tsv
python result/checkpoint.py summary > result/audit-final.log
cd result
python checker.py g3-k8-cont-control.log g4-k11-cont-control.log > checker-cont.log
python checker.py g3-k8-clique-control.log g4-k11-clique-control.log > checker-clique.log
python checker.py g3-k8-cont-s0.log g4-k11-cont-s0.log > checker-cont-s0.log
```

Replay the final audit with python checkpoint.py summary from result. It reports 1953 EXHAUSTED, 464020460 completed nodes, solutions 0. python checkpoint.py pending prints nothing; no resume command is needed. To replay the continuation computation, run the driver with the saved n5-triple-parts.txt and a fresh tag in a separate copy of the directory (avoid double-counting duplicate logs). Compiler warnings were the same intentionally unbraced-loop and renamed-unused-main warnings as before, plus an intentionally single-line if/continue followed by declarations. No compiler error. The report's historical section below describes the first turn and its then-incomplete state; its pending counts are no longer current.

## Historical checkpoint (first turn; preserved for provenance)

# Independent recount, 2026-11-30 - PARTIAL

ChatGPT wrote both programs from the definition. Only athanor-oeis/RULES.md was read via GitHub before computation; no other lab files, existing code, web or literature searches. Human guide review/rerun under section 4a is pending.

## Results

N3 and N4 agree; N5 is NOT yet established. No 18-point witness found in the completed parts. G5 size 15 exists. Count results (raw logs include all parts and timings):

| n | size | symmetry | solutions | weighted | wall s |
|---|---|---|---:|---:|---:|
|3|8|off|984|984|0.01|
|3|8|on|22|984|0.01|
|3|9|off|0|0|0.03|
|3|9|on|0|0|0.00|
|4|11|off|24288|24288|21.93|
|4|11|on|506|24288|3.36|
|4|12|off|0|0|22.15|
|4|12|on|0|0|2.10|
|5|15|on, first|witness|not counted|4.65|

The split wrapper also counted 22 orbits (984 weighted) for G3 size 8 in 0.23 s and 506 orbits (24288 weighted) for G4 size 11 in 14.04 s. The separate checker passed all 42 printed witness records (including the duplicate G5 FOUND line). It tests distinct in-grid points, affine rank 4, and every five-subset for consistency of 2*c dot p+b=|p|^2 by integer row elimination: a consistent real system gives a finite center and positive radius since points are distinct. It shares no code with the search. It verifies explicit witnesses, not the complete search independently.

G3: (0,0,0) (0,0,1) (0,0,2) (0,1,1) (0,2,0) (1,1,1) (2,0,1) (2,2,2)

G4: (0,0,0) (0,0,1) (0,0,2) (0,0,3) (0,1,1) (0,3,1) (1,1,1) (2,2,0) (2,3,0) (3,1,2) (3,3,3)

G5: (0,0,0) (0,0,1) (0,0,2) (0,0,3) (0,0,4) (1,2,1) (1,3,4) (1,4,1) (2,2,3) (2,3,4) (3,1,2) (3,4,4) (4,1,3) (4,2,0) (4,3,0)

## Exact geometry and completeness

A line meets a sphere in at most two points; a plane meeting a sphere in four distinct points cuts a circle. Four concyclic points with circle center c and normal w forbid a non-planar admissible set: sphere centers c+t*w through that circle have the same distance to each circle point; equating the squared distance to an outside point gives a linear equation for t with nonzero coefficient. Four noncoplanar points uniquely determine a sphere by three independent linear center equations. A non-planar set has an affine basis of four points; retain these and add arbitrary points of the set to obtain any smaller target size >=4. Admissibility is hereditary. This proves facts 1-3. The lifted determinant alone cannot distinguish a plane because x,y,z,1 can already be dependent (fact 4).

For triple a,b,c set u=b-a, v=c-a, w=u cross v, W=w dot w. If W=0, no circle through the three collinear points exists. Otherwise h=(v cross w)*|u|^2+(w cross u)*|v|^2 satisfies h dot u=W*|u|^2, h dot v=W*|v|^2, h dot w=0. The circle is exactly w dot r=0 and W*|r|^2=h dot r for r=x-a. C(a,b,c) is its mask excluding the triple. For fourth point d set r=d-a and D=w dot r. If D!=0, H=(v cross r)*|u|^2+(r cross u)*|v|^2+w*|r|^2 solves the three center equations. The unique sphere is D*|x-a|^2=H dot (x-a). With G=H+2*D*a and B=G dot a-D*|a|^2, test D*|x|^2-G dot x+B=0. The mask S(a,b,c,d) excludes the four; each noncoplanar quadruple is stored under all four triples plus the remaining point. Coplanar quadruples give empty sphere masks. Any cospherical five with a coplanar four already contains four concyclic points; every four of any remaining forbidden five is noncoplanar. Thus excluding all circle-fours and the detected sphere-fives is equivalent to admissibility at non-planar leaves. No plane determinant is used. All geometry is exact signed 64-bit arithmetic: differences <=4, squared lengths <=48, cross-product components <=32, W<=3072, |D|<=384, h components <=24576, and subsequent products are far below 64-bit limits. Masks are unsigned 128-bit (125 points maximum).

## All pruning rules

1. Increasing point IDs x*n*n+y*n+z enumerate each set once. At a node with chosen prefix P, a candidate graph has edges for pairs not known to form a forbidden subset with P. Initially complete after one point. Adding v restricts the child candidates to its neighbors among remaining IDs; a missing edge witnesses a forbidden subset. Preserve previous nonedges and remove new pairs a,b that make a circle-four with v and one old chosen point or a sphere-five with v and two old chosen points. This is precisely the C and S mask test. Every forbidden four or forbidden five without a circle-four is detected when its third-from-last point is selected, then its last point is excluded when its second-from-last is selected. Every deletion is necessary for any non-planar admissible extension. No new graph update is needed when at most one more point is required. At target size test non-planarity by scalar triple products with the first point.
2. If the remaining candidate count is below the missing-point count, prune, including after a choice and when ending the branching loop. Too few points remain.
3. Greedily partition candidates into independent classes of the compatibility graph. Any valid extension is a clique and uses at most one per class; fewer classes than missing points proves impossibility. Early exit at the required number makes no pruning decision.
4. The 48 axis permutations and reflections preserve distances and affine dimension. Keep only the lexicographically least sorted set in each orbit. Every sorted prefix P of a least full set S is itself least: if g(P) were smaller, the first |P| points of g(S) would be <=g(P)<P, contradicting leastness of S. The smallest differing mask bit implements the comparison. Weight canonical leaves by 48 divided by their stabilizer size. Symmetry-off mode omits the canonical test and weighting.

## Parts and checkpoint

Part a fixes the lowest ID. Off: all 0..n^3-1. On: singleton representatives have 0<=x<=y<=z<=floor((n-1)/2) by reflections then sorting. G3 IDs 0,1,4,13; G4 0,1,5,21; G5 0,1,2,6,7,12,31,32,37,62. All smaller-grid parts finished in both modes. Raw logs list every part. Count-mode EXHAUSTED means complete traversal even if solutions exist. First-mode FOUND is not exhaustion.

G5 first-ID parts 0 and 1 were interrupted, so their runs contribute NO completed-part counts. They were re-partitioned from scratch by the second ID b. search_parts.cpp includes the unchanged search.cpp, initializes chosen={a,b}, candidates >b, and removes exactly circle-four pair conflicts with a,b; no sphere-five pair conflict exists with only two selected points. This is exactly the original child graph. Only canonical pairs are used (prefix proof above); all such pairs must finish to cover the original first-ID part. The split recount controls match original totals. The explicit list of all 108 refined parts, including 8 unsplit first-ID parts and 100 canonical pairs, is parts.tsv; each line has its status and node count. 86 exhausted, 22 pending, 73232612 DFS nodes in completed disjoint parts. All completed parts returned zero. Counts are calls to DFS including immediate prunes. No interrupted subpart contributes a count.

Pending second IDs for a=0: 1,2,3,4,6,7,8,9 (8 of 34).
Pending second IDs for a=1: 2,3,5,6,7,8,9,10,11,12,13,14,16,17 (14 of 66).
The split runs were stopped during the next subpart and must restart that subpart whole. No processes remain running. No conclusion for the pending regions, and no maximum claimed for G5. Resume via search_parts 5 18 0 1 9 and search_parts 5 18 1 2 17, or one exact second-ID at a time; save each finished line. These ranges contain all and only the pending canonical pairs. A future result requires all pending parts, not a fraction of them.

## Machine and replay

x86_64 Intel Xeon Platinum 8573C; 5 visible logical CPUs, cgroup quota 400000/100000 (4 cores), memory limit 4294967296 bytes (4 GiB), host-visible 5.8 GiB. g++ (Debian 14.2.0-19) 14.2.0; Python 3.13.5. G5 sphere table 635500000 bytes per process. Compiler warning: misleading indentation in setup (N=p.size() and full assignment intentionally outside the loops); wrapper warning for renamed unused unsplit_main lacking explicit return. That function is never called. Redundant initial rhs assignment overwritten before use. Source unchanged from runs.

Commands run from result's parent directory unless indicated. Each search command used /usr/bin/time -p and redirected stdout/stderr to the matching result log. Parallel launches are noted; times in logs include setup. First part-0 attempt was interrupted by the shell timeout; its renamed log is g5-k18-part0-interrupted.log. Repeated unsplit part 0 and part 1 ran 752.99 s each before SIGTERM; split runs 122.69 and 122.68 s before SIGTERM at 05:12:28 UTC. Earlier completed parts 2..61 took 106.56 s, part 62 took 6.31 s.

```
cd result
g++ -std=c++17 -O3 -march=native -Wall -Wextra search.cpp -o ../search
cd ..
/usr/bin/time -p ./search 3 8 0 count >result/g3-k8-off.log 2>&1
# five concurrent commands
/usr/bin/time -p ./search 3 8 1 count >result/g3-k8-s1.log 2>&1
/usr/bin/time -p ./search 3 9 1 count >result/g3-k9-s1.log 2>&1
/usr/bin/time -p ./search 4 11 0 count >result/g4-k11-s0.log 2>&1
/usr/bin/time -p ./search 4 11 1 count >result/g4-k11-s1.log 2>&1
/usr/bin/time -p ./search 4 12 1 count >result/g4-k12-s1.log 2>&1
# three concurrent commands, shell timeout; first part 0 log later renamed
/usr/bin/time -p ./search 5 15 1 first >result/g5-k15-s1.log 2>&1
/usr/bin/time -p ./search 5 18 1 count 0 >result/g5-k18-part0-interrupted.log 2>&1
/usr/bin/time -p ./search 5 18 1 count 62 >result/g5-k18-part62.log 2>&1
# three detached concurrent commands during the turn
/usr/bin/time -p ./search 5 18 1 count 0 >result/g5-k18-part0.log 2>&1
/usr/bin/time -p ./search 5 18 1 count 1 >result/g5-k18-part1.log 2>&1
/usr/bin/time -p ./search 5 18 1 count 2 61 >result/g5-k18-parts2-61.log 2>&1
# additional exclusion controls, concurrent
/usr/bin/time -p ./search 3 9 0 count >result/g3-k9-s0.log 2>&1
/usr/bin/time -p ./search 4 12 0 count >result/g4-k12-s0.log 2>&1
cd result
g++ -std=c++17 -O3 -march=native -Wall -Wextra search_parts.cpp -o ../search_parts
cd ..
# two detached concurrent runs, alongside unsplit 0 and 1
/usr/bin/time -p ./search_parts 5 18 0 1 124 >result/g5-k18-split0.log 2>&1
/usr/bin/time -p ./search_parts 5 18 1 2 124 >result/g5-k18-split1.log 2>&1
# split controls, concurrent
/usr/bin/time -p bash -c 'for a in 0 1 4 13; do ./search_parts 3 8 $a 0 26 || exit; done' >result/g3-k8-split-check.log 2>&1
/usr/bin/time -p bash -c 'for a in 0 1 5 21; do ./search_parts 4 11 $a 0 63 || exit; done' >result/g4-k11-split-check.log 2>&1
cd result
python checker.py g3-k8-off.log g3-k8-s1.log g4-k11-s0.log g4-k11-s1.log g5-k15-s1.log >checker.log
python checker.py g3-k8-split-check.log g4-k11-split-check.log >checker-split.log
```

Branch chatgpt/2026-11-30-nonplanar18, requested result directory only. Manifest lists all other delivery files (not itself); readback compared with local hashes. No main changes, workflows, third-party code/data, submissions or direct messages. Verdict partial, not a certificate of N5.
