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
