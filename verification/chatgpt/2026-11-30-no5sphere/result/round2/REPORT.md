# Round 2: corrected planar control, strict C and nonplanar A

Idea: Aleksei Kudriashov (task dated 30 November 2026). Independent computation by ChatGPT, 29 November 2026 UTC. No literature search, published constructions, or OEIS submission. The comparison values were supplied by the user. This report supersedes the first report's planar-control interpretation and bounds for A(5).

## Claims

- Circle-only maximum on n x n for n=1..7: 1,3,5,7,9,11,14, exact.
- Circle-or-line maximum: 1,3,5,7,9,11,14, exact; agrees with the corrected A395821 definition and all seven supplied terms. The first delivery computed circle-only, not circle-or-line.
- C (sphere OR plane): C(1)=1, C(2)=4, C(3)=8, C(4)=11, exact. 14 <= C(5) <= 16; 17 <= C(6) <= 24. C(3), C(4) agree with the reported literature values. The reported C(5)=14 has a reproduced lower bound, but not a completed optimality proof. The reported C(6)=18 has not yet been reproduced or excluded. No discrepancy proved. No computation for C(7)..C(10).
- A (positive finite-radius spheres only): A(5)=17 exactly, closing the previous [17,21] interval. Prior A(1)..A(4)=1,4,9,12 and 20 <= A(6) <= 29 are unchanged.
- B(n), maximum nonplanar A set: B(3)=8, B(4)=11, exact; 15 <= B(5) <= 17. All A-maximizers for n=3,4 are planar. Whether all A(5)-maximizers are planar is unresolved. The n=6 question is also open. n=1 is trivially planar; n=2 has both planar and nonplanar maximizers (a unit tetrahedron is nonplanar).

## Evidence and proof

Planar: make_variants.py derives circle2.cpp from the first search.cpp, adding exact collinearity tests on triples and a capacity-three constraint for every grid line with at least four points. Its ordered subset search is unchanged. No symmetry reduction for these planar proofs. Every forbidden four-set is contained in a generated circle or (strict mode) line. All 14 maxima and witnesses are in RUNS2.log and witnesses2.json.

C: five lifted points (x,y,z,x*x+y*y+z*z) are affinely dependent iff they lie in an affine hyperplane of R^4. A defining equation either has zero squared-norm coefficient (a genuine plane in R^3), or yields a sphere by completing the square; five distinct points imply positive radius. Four concyclic or collinear original points have affinely dependent lifts, so any fifth makes a forbidden five-set. For target >=5 those quadruples may therefore be forbidden outright. C(1), C(2) follow directly from the definition and the unit cube sphere; C(6)<=24 follows by six parallel coordinate planes with capacity four.

Nonplanar A: any four concyclic points together with a selected point outside their plane are cospherical. Thus nonplanar sets satisfy no four concyclic and no five cospherical. Conversely, these two conditions plus affine dimension three suffice. If the first four points of a cospherical five-set are coplanar, they are concyclic; otherwise the first four determine the unique sphere. This is why the nonplanar solver can ignore coplanar quadruples in its five-point sphere table. It tests dimension three at target. Every nonplanar set of size >=t>=4 has a nonplanar t-subset by retaining an affinely independent tetrahedron, so target exclusion proves the upper bound.

cubic2.cpp precomputes b3 (all fourth completions of forbidden quadruples) and b4 (all fifth completions of forbidden quintuple constraints), using the integer cross-product formulas in the first report. For strict b4, a noncoplanar quadruple determines a sphere; a coplanar quadruple not already forbidden by b3 determines a unique plane; a forbidden four-set may be assigned all completions. All completion masks are stored for arbitrary order via combinadic indices of sorted triples/quadruples. Distinct indices only. All arithmetic is integer and within int64 for n<=5.

Search invariant: S is the selected set, D the candidate points individually compatible with S; graph edges on D mean the pair can be added together without violating any constraint involving already chosen points. Adding v retains only its neighbors, then deletes edges newly forbidden by v and one or two old selected points, using b3/b4. Hence every extension of required size is a clique in this graph. Greedy independent color classes bound clique size by the number of classes. Branch in reverse color order, removing each tried vertex; remaining vertices have no larger color index, so the color bound safely stops a branch. At the first two levels, branch in increasing index order instead. Disjoint shell/plane partitions give additional safe capacity-four bounds. In cubic2plus.cpp, degree peeling removes a vertex with fewer than need-1 neighbors, and edge peeling removes an edge with fewer than need-2 common neighbors; no target-size clique can use either. These cuts preserve all target cliques even if the remaining graph is only a necessary-compatibility graph. Choosing independent color classes differently cannot invalidate the bound.

Symmetry: order points by descending lexicographic sorted absolute doubled coordinates relative to the cube centre, then lexicographic coordinates. In the lexicographically least sorted list among the 48 signed-coordinate-permutation images of a set, its first index must be the first representative of its orbit. Every initial prefix is itself lexicographically least among its images, since a smaller image of the prefix gives a smaller image of the whole list. First three selected points are increasing and canonicalized; thereafter arbitrary color order is allowed. Roots are indices 0,8,32,56,64,76,100,112,118,124 for n=5. Root ranges and second-point ranges are half-open. An interrupted root is not an UNSAT root; a SECOND line is emitted only after its whole second-point branch is exhausted.

A(5) proof coverage at target 18: plus run roots 1..9 (half-open 1..10) completed; plus run root 0 completed second indices 1..18 before interruption, and only 1..11 are needed. Resume solver exhausted second indices 12..19 (12..20) and 20..124 (20..125). These ranges exhaust the canonical root 0 search; any index omitted by a cardinality bound has insufficient later points. Thus no nonplanar 18-set. The first report's planar5.cpp proves maximum 17 within all planes, replayed in this round, and its 17-point witness remains valid. Hence A(5)=17. Since any strict set of size>=5 is nonplanar, C(5)<=17 as well. The strict target-17 run with cubic2 completed root 0 seconds 1..18 before interruption (only 1..10 needed). cubic2resume finished root 0 seconds 11..18 and 19..124, and roots 1..9. These ranges cover all possibilities, proving C(5)<=16. The intermediate target-19 and target-21 searches are redundant after this proof.

Independent checks: check2.py independently tests all required subsets of witnesses2.json by integer rank elimination, not geometric mask generation, and checks affine dimension of B witnesses. strict3.cpp (generated from the separate first-round independent3.cpp by replacing the five-point predicate with rank_of(eq,4)==4) exhausts all 2^27 subsets via immediate-subset DP. It gives C(3)=8 and 144 maximum sets, matching the new search maximum. All of these are replayable human-checkable computational proofs; no SAT solver, DRAT/LRAT, or formally checked proof was used. Greedy6.cpp is a deterministic seeded construction search only; failures are not upper bounds. The B(5)=15 witness size is a lower bound, not an exact term.

## Replay

Run in the round2 directory. Compiler GCC 14.2.0, AMD EPYC 9V74, 5 logical CPUs, quota 4, cgroup memory 4294967296 bytes (4 GiB). Same container as round 1. Run times and checkpoints in RUNS2.log; wall times of concurrent runs include contention. The derived source SHA-256 values are recorded in the log. No third-party code or data.

```
python make_variants.py
g++ -O3 -std=c++17 circle2.cpp -o circle2
g++ -O3 -march=native -std=c++17 -Wall -Wextra cubic2.cpp -o cubic2
g++ -O3 -march=native -std=c++17 cubic2plus.cpp -o cubic2plus
g++ -O3 -march=native -std=c++17 cubic2resume.cpp -o cubic2resume
g++ -O3 -march=native -std=c++17 -Wall -Wextra greedy6.cpp -o greedy6
for n in 1 2 3 4 5 6 7; do for s in 0 1; do /usr/bin/time -p ./circle2 2 "$n" 0 "$s"; done; done
for n in 3 4; do if [ "$n" = 3 ]; then max=9; else max=12; fi; for k in "$max" "$((max-1))"; do for s in 0 1; do /usr/bin/time -p ./cubic2 "$n" "$s" "$k"; done; done; done
/usr/bin/time -p ./cubic2 5 1 14
/usr/bin/time -p ./cubic2plus 5 0 18 1 10
/usr/bin/time -p ./cubic2plus 5 0 18 0 1 1 12
/usr/bin/time -p ./cubic2resume 5 0 18 0 1 12 20
/usr/bin/time -p ./cubic2resume 5 0 18 0 1 20 125
/usr/bin/time -p ./cubic2resume 5 1 17 0 1 1 11
/usr/bin/time -p ./cubic2resume 5 1 17 0 1 11 19
/usr/bin/time -p ./cubic2resume 5 1 17 0 1 19 125
/usr/bin/time -p ./cubic2resume 5 1 17 1 10
/usr/bin/time -p ./greedy6 6 1 200000 18 42
/usr/bin/time -p ./greedy6 5 0 400000 15 2026
sed 's/rank_of(eq,3)!=rank_of(eq,4)/rank_of(eq,4)==4/' ../independent3.cpp >strict3.cpp
g++ -O3 -std=c++17 strict3.cpp -o strict3
/usr/bin/time -p ./strict3
/usr/bin/time -p python check2.py witnesses2.json
g++ -O3 -std=c++17 ../planar5.cpp -o planar5
/usr/bin/time -p ./planar5
```
The root-0 replay command restricted to 1..12 repeats the completed portion of the interrupted full-root run (the latter actually reached index 18). The raw recorded node counts for the restricted replay need not equal the full interrupted run's final node count.

## Limits and next step

No claim C(5)=14 or C(6)=18 as exact; no proof yet B(5)=15. The target-15 and target-16 C5 searches were interrupted. Target 17 is exhausted. Next complete C target 16 and 15, and B target 17 and 16. For C target 15, root 0 seconds 1..12 were completed; for C target 16, see RUNS2.log. For B target 17, earlier round-2 root-0 seconds 1..6 completed. These checkpointed branches can be replayed using cubic2resume. For C6, try additional seeded construction/local search or a larger exact solver. No active background work is promised. Lab guide review/replay is still required.
