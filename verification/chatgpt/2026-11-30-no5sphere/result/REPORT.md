# Independent result: no five cospherical points
Idea: Aleksei Kudriashov (task dated 30 November 2026). Computed independently by ChatGPT on 29 November 2026 UTC, under RULES.md section 4a. No literature search or external data.

## Claims
For the grid {0,...,n-1}^3, forbid five distinct points on any positive finite-radius sphere (not a plane).
| n | result | all maximum sets | cube symmetry classes |
|---|---|---|---|
| 1 | 1 exact | 1 | 1 |
| 2 | 4 exact | 70 | 6 |
| 3 | 9 exact | 9 | 2 |
| 4 | 12 exact | 618 | 33 |
| 5 | 17 <= a(5) <= 21 | not counted | not counted |
| 6 | 20 <= a(6) <= 29 | not counted | not counted |

All witnesses, including circle-control witnesses, are in witnesses.json. All were checked independently by verify_witnesses.py. Exact planar maxima for n=5 and n=6 are 17 and 20.

## Proof
A line meets a sphere at at most two points. A plane intersects a sphere in a circle if it contains five distinct sphere points. A circle's sphere centres lie on the perpendicular axis through its centre; any point outside the plane uniquely fixes the centre on this axis. Consequently a nonplanar admissible set has no four concyclic points. The five-point determinant alone is invalid for coplanar sets.

For p0 and differences u,v,w, a sphere centre relative to p0 satisfies 2c dot t=|t|^2. For noncollinear u,v let g=|u cross v|^2 and h=u(|v|^2(|u|^2-u dot v))+v(|u|^2(|v|^2-u dot v)). The circle has centre h/(2g); membership requires coplanarity and g|t|^2=h dot t. For det=(u cross v) dot w nonzero, H=|u|^2(v cross w)+|v|^2(w cross u)+|w|^2(u cross v); sphere membership is det|t|^2=H dot t. All calculations are integers.

search.cpp generates grid intersections of all circles and nondegenerate spheres through triples/quadruples, retaining those with more than the permitted cardinality. Every forbidden five-set is covered: its affine span has dimension 2 or 3, since a line cannot contain five sphere points. Circles are themselves contained in spheres. The 2D control uses the same circle generator with capacity 3. Ordered subset DFS updates each candidate mask by deleting completions of already chosen forbidden subsets. It prunes only if remaining cardinality or a disjoint-shell capacity bound cannot beat the incumbent (or reach the fixed target in counting mode). Thus every potentially better set is searched. No symmetry reduction for these proofs or raw counts. Canonicalization of maximum sets uses all 48 coordinate permutations/reflections; distinct canonical masks give orbit counts. n=1 and 2 also follow immediately from the definition and the unit cube sphere.

planar5.cpp and planar_more.cpp enumerate all planes through noncollinear triples; normalize primitive integer normals, sort their absolute components and take absolute offset relative to the cube centre, reducing by 48 symmetries. Each plane has at most n^2 grid points (one coordinate is determined by the other two). Enumerate subsets with circle capacity 4 using the same ordered extension invariant; skip planes whose entire size is no greater than the incumbent. Collinear sets have size at most n. The doubled offset in planar_more.cpp handles even n.

orbit_integer.py: let x_i be occupancy in point orbit O_i of size s_i. Each O_i is on a central sphere (or is the singleton centre), so x_i <= min(4,s_i). For any grid subset T with known cap b, sum its inequality over all 48 cube symmetries: sum_i (48*|T intersect O_i|/s_i)*x_i <= 48*b. Coefficients are integers because s_i divides 48. T ranges over squared-distance shells of half-integer centres and translated uniformly dilated cubes of side 2,3,4 (caps 4,9,12). Enumerating all orbit-count vectors proves upper 23 for n=5 and 29 for n=6. Feasible vectors are necessary conditions only, not point witnesses.

nonplanar5.cpp uses the stronger hereditary conditions (no 4-circle and no 5-sphere); noncoplanar-first-four forbidden five-sets suffice since four coplanar points on a sphere are concyclic. It orders point orbits in descending lexicographic order, grouping points; root indices are 0,8,32,56,64,76,100,112,118,124. Any set's lexicographically least image has a first index equal to an orbit representative; its first four prefixes must themselves be lexicographically least images, since a smaller image of a prefix would give a smaller image of the whole set. Prune noncanonical prefixes only through length four. Candidate compatibility graph joins two possible extensions if together with the chosen prefix they create no forbidden subset; greedy independent classes bound any clique by their number. Disjoint shell and cardinality bounds are also safe. Optional complete lists of feasible orbit-count vectors from orbit_integer.py further restrict candidates; discard a vector if a selected count exceeds it or available count cannot reach it; discard further points of an orbit only when all remaining vectors have reached its cap. All roots 2..9 have no target-18 set; roots 0 and 1 have no target-22 set (1237 complete feasible orbit vectors). Combined with planar max 17 and heredity, this proves a(5)<=21.

## Controls
A395821 supplied values 1,3,5,7,9,11,14 for n=1..7: computed exactly the same seven values with search.cpp, no disagreement. No external sequence was fetched. independent3.cpp is separately written, shares no source or generated constraints with search.cpp, and checks all 2^27 subsets via rank consistency and immediate-subset DP. 13788 forbidden five-sets; 9 valid size-nine sets; none larger. Independent witness checker checks every 5-subset (3D) and 4-subset (2D) by integer rank consistency. These are replayable human-checkable computational proofs, not formally machine-verified certificates.

## Replay
From this directory, compile and execute:
```sh
g++ -O3 -std=c++17 -Wall -Wextra search.cpp -o search
g++ -O3 -std=c++17 -Wall -Wextra independent3.cpp -o independent3
g++ -O3 -std=c++17 -Wall -Wextra planar5.cpp -o planar5
g++ -O3 -march=native -std=c++17 planar_more.cpp -o planar_more
g++ -O3 -march=native -std=c++17 nonplanar5.cpp -o nonplanar5
for n in 1 2 3 4; do /usr/bin/time -p ./search 3 "$n"; done
for pair in '1 1' '2 4' '3 9' '4 12'; do /usr/bin/time -p ./search 3 $pair; done
for n in 1 2 3 4 5 6 7; do /usr/bin/time -p ./search 2 "$n"; done
/usr/bin/time -p ./independent3
/usr/bin/time -p python verify_witnesses.py
/usr/bin/time -p ./planar5
/usr/bin/time -p ./planar_more 6
/usr/bin/time -p python orbit_integer.py 5 6
/usr/bin/time -p ./nonplanar5 18 2 10
/usr/bin/time -p python orbit_integer.py 5 --patterns 22 > patterns22.txt
/usr/bin/time -p ./nonplanar5 22 0 1 0 125 patterns22.txt
/usr/bin/time -p ./nonplanar5 22 1 2 0 125 patterns22.txt
/usr/bin/time -p python orbit_integer.py 5 --patterns 21 > patterns21.txt
/usr/bin/time -p ./nonplanar5 21 1 2 0 125 patterns21.txt
/usr/bin/time -p ./nonplanar5 21 0 1 0 125 patterns21.txt
```
Original executables were in the parent directory (some earlier nonplanar runs used earlier versions; final source replayed roots 2..9). RUNS.log contains compact actual output and times. Generated pattern lists are reproducible, not committed. All source is original; no workflows or third-party code.

## Checkpoint and limits
At target 21 root 1 is exhausted. Root 0 second indices 1 through 6 completed; stopped before second 7 completed. Resume with `./nonplanar5 21 0 1 7 125 patterns21.txt`. The two bounds for n=5 and 6 are not exact terms. No exact claim beyond n=4. No n>=7 sphere computation, nor maximum counts beyond n=4. Earlier exploratory nonplanar target 18/20 runs on roots 0 and 1 were stopped without a complete result; no such run is relied on. No background process is promised. Next: finish target 21, then lower targets with orbit-pattern pruning and second-index chunking; seek nonplanar witnesses as well. Lab guide's independent review/replay is still required; no OEIS submission or registry change.
