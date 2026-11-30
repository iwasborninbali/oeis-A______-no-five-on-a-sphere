# Verification certificate: points of the cubic grid with no five on a sphere

Written by the lab's guide on 30 November 2026. Times are UTC unless said otherwise.

## Claim

a(n) is the largest size of a set of points of {0, ..., n−1}^3 with no five points on a common sphere (positive
finite radius; a plane is not a sphere).

1. a(1) = 1, a(2) = 4, a(3) = 9, a(4) = 12.
2. a(5) = 17.

Stated beside the claim and not part of it (each with its own standing under "Not covered"): 20 ≤ a(6) ≤ 29; the
largest admissible set not contained in a plane has 8 points for n = 3 and 11 for n = 4, and between 15 and 17 for
n = 5; C(3) = 8, C(4) = 11, 14 ≤ C(5) ≤ 16, 17 ≤ C(6) ≤ 24, where C(n) forbids five points on a sphere or on a
plane.

## The written argument

**Lemma.** If four points of an admissible set S lie on a circle, S lies in the plane of that circle.
*Proof.* Let the circle be in the plane P with centre m, and let q be a point of S outside P. The spheres through
the circle are those with centre on the line through m perpendicular to P; the centre equidistant from q and from
the circle exists and is unique because q is not in P. So the four points and q are five points of S on a sphere.

**Two cases.** An admissible set of K points either lies in one plane P, and then K points of P with no five on a
circle exist (inside a plane, five points are on a sphere exactly when they are on a circle); or it does not, and
then by the lemma it has at most three points on every circle and at most four on every sphere. So if

- question B(P), "K points of P, at most four on every circle of P", has no solution for every plane section P of
  the grid with at least K points, and
- question A, "K grid points, at most four on every sphere and at most three on every circle", has no solution,

then a(n) < K. Question A does not exclude sets in a plane; that only makes it harder to refute.

**The symmetry step (used for n = 4, K = 13 only).** The 48 symmetries of the cube map admissible sets to
admissible sets. The 64 points of {0..3}^3 fall into four orbits (8 corners, 24 edge points, 24 face points, 8
inner points), each on one sphere about the centre, so an admissible set has at most four points in each orbit, and
a set of 13 has at least one point in each. Moving that point by a symmetry, a solution of question A with 13
points, if one exists, can be taken to contain (0, 0, 1). `verification/audit/orbits.py` checks the orbit facts.

## Evidence

### Producer 1: the guide's SAT proofs (`programs/`)

`spheres.py` writes a whole question; `split4.py` writes question A and the questions B(P). The cardinality
condition is a sequential counter. Solver: CaDiCaL 1.7.3, writing DRAT proofs. Checker: drat-trim (commit 2e3b2dc
of its repository), which accepts a refutation only if every step follows.

| Statement | Questions | Result |
|---|---|---|
| a(2) ≤ 4 | whole question, K = 5 | refuted, proof VERIFIED |
| a(3) ≤ 9 | whole question, K = 10 (13,788 five-point clauses) | refuted, proof VERIFIED |
| a(4) ≤ 12 | 18 questions B(P), K = 13 (every plane section with at least 13 points: the 12 coordinate planes and 6 diagonal planes, 16 points each) | 18 refuted, 18 proofs VERIFIED |
| | question A, K = 13, with (0, 0, 1) forced in: 818 variables, 614,454 clauses | refuted (33 minutes); proof of 363 MB VERIFIED (5,698 s; 329,907 clauses and 5,290,502 lemmas in the core) |
| planar half of a(5) ≤ 17 | 45 questions B(P), K = 18 (every plane section with at least 18 points) | 45 refuted, 45 proofs VERIFIED |
| in a plane, at most 20 for n = 6 | 72 questions B(P), K = 21 (every plane section with at least 21 points) | 72 refuted, 72 proofs VERIFIED |
| no non-planar admissible set of 9 points for n = 3 | question A, K = 9 | refuted, proof VERIFIED |
| C(3) ≤ 8 | whole question "sphere or plane", K = 9 | refuted, proof VERIFIED |

Lower bounds by explicit sets (`data/witnesses.json`), each tested from the definition, every five points:
a(2) ≥ 4, a(3) ≥ 9, a(4) ≥ 12, a(5) ≥ 17, a(6) ≥ 20 (all five sets lie in a plane); non-planar 8, 11, 15 for
n = 3, 4, 5; C(3) ≥ 8, C(4) ≥ 11, C(5) ≥ 14, C(6) ≥ 17. The sets for n = 5 and 6 and the non-planar 8 and 15 are
the agent's; the others are models of the guide's SAT questions.

### The audit of the questions (`verification/audit/`, shares no code with `programs/`)

A refutation proves the claim only if every clause of the formula is a true consequence of the hypotheses.
`audit_cnf.py` and `audit_planes.py` read each formula and test, by exact rank computations on the rows
[x²+y²+z², x, y, z, 1]: every five-point clause names five points on one sphere; every four-point clause four
points on one circle; the unit clauses are the stated ones (the forced point; in B(P) exactly the points outside
P); everything else equals the counter "at least K" rebuilt from its definition; and the plane sections met in
the files are exactly the plane sections with at least K points found by brute force. All passed
(`verification/guide-2026-11-30/*/audit*.txt`). The question files rebuilt from scratch on 30 Nov had the same
SHA-256 as the ones proved. Controls that the questions are not empty of solutions: question A for n = 4, K = 11
is satisfiable, and its model is a non-planar admissible set of 11 points; for n = 3, K = 9 nine questions B(P)
are satisfiable; the number of five-point clauses for n = 3 (13,788) equals the number of forbidden five-sets
counted by the agent's separate brute-force program.

Three more programs of the guide's stand between the agents' searches and the claim, none sharing code with them:

- `check_ledger.py` reads the second agent's table of parts and checks that every part is a prefix least under the
  48 symmetries, that no part is a prefix of another, and that every least one-point prefix is a part or is
  covered by all its least extensions: 1,953 parts, complete.
- `count_nonplanar.py` counts the non-planar admissible sets for n = 3 by plain enumeration with rank tests: 984 of
  eight points, none of nine, the second agent's numbers.
- `geometry_sums.cpp` counts, from the linear equations of a centre, the grid points on the circle of every
  triple and on the sphere of every quadruple: the two sums equal the ones the first agent's program prints for
  n = 3, 4, 5 (155,640 and 38,157,644 for n = 5), and for n = 4 the first is four times the 6,360 four-point
  clauses of the guide's formula. So the forbidden structure the first search runs on is the right one at n = 5.

### Producer 2: a ChatGPT agent's exhaustive searches (`verification/chatgpt/2026-11-30-no5sphere/`)

Thread `compute-no5sphere` through the lab's bridge, 30 Nov 2026 (WITA), two rounds; the task is `TASK.md`, the
delivery is `result/` (branch `chatgpt/2026-11-30-no5sphere` of the lab's hub, commit e851d75; `MANIFEST.sha256`
verified by the guide). The agent did not see the guide's programs; the guide's programs were written without the
agent's.

| Statement | Program | Method |
|---|---|---|
| a(1..4) = 1, 4, 9, 12; numbers of maximum sets 1, 70, 9, 618 (1, 6, 2, 33 up to symmetry) | `search.cpp` | plain ordered search over all subsets, no symmetry reduction; bounds by concentric shells |
| a(3) = 9 again | `independent3.cpp` | all 2^27 subsets, rank test, shares nothing with `search.cpp` |
| planar maxima 12, 17, 20 for n = 4, 5, 6 | `planar5.cpp`, `planar_more.cpp` | every plane up to symmetry, exhaustive search inside it |
| no non-planar admissible set of 9 (n = 3), 12 (n = 4), 18 (n = 5) points | `round2/cubic2.cpp` and its two variants made by `round2/make_variants.py` | clique search on the compatibility graph with greedy colouring bounds; the first three points increasing and least under the 48 symmetries |
| C(3) = 8, C(4) = 11, C(5) ≤ 16 | the same programs in strict mode | |
| a(5) ≤ 23, a(6) ≤ 29 | `orbit_integer.py` | every shell and every dilated copy of the grids of side 2, 3, 4 gives, summed over the 48 symmetries, a linear inequality on the numbers of points per orbit; all orbit-count vectors are enumerated |

Together: a(5) ≤ 17 from "planar maximum 17" and "no non-planar set of 18"; a(5) = 17 with the witness.

### Producer 3: a second ChatGPT agent's separate search (`verification/chatgpt/2026-11-30-nonplanar18/`)

Thread `verify-nonplanar18`, 30 Nov 2026 (WITA), two replies; the task is `TASK.md` (sent as text alone: an archive
of this repository would have carried the first agent's programs); the delivery is `result/` (branch
`chatgpt/2026-11-30-nonplanar18`, commit 2b2a04e; `MANIFEST.sha256` verified by the guide, 49 files). The agent was
told to read nothing but its task; it reports having read the lab's `RULES.md` besides and no other file. The
first agent's programs were public at that time, so its blindness rests on that instruction.

| Statement | Program | Method |
|---|---|---|
| non-planar maximum 8 for n = 3 and 11 for n = 4; 984 sets of eight points (22 up to symmetry) and 24,288 sets of eleven (506 up to symmetry), each total obtained with and without the symmetry reduction; none of nine, none of twelve | `search.cpp` | points taken in increasing number; a compatibility graph on the candidates; a greedy colouring bound; with symmetry, every sorted prefix must be least under the 48 symmetries |
| a non-planar admissible set of 15 points for n = 5 | `search.cpp` | first set found; tested by its separate `checker.py` and by the guide's function |
| **no non-planar admissible set of 18 points for n = 5** | `search.cpp` (8 parts fixing the first point), `search_parts.cpp` (78 parts fixing two points), `search_prefix.cpp` (1,867 parts fixing three points) | 1,953 parts, 464,020,460 nodes, no solution. `search_prefix.cpp` adds two prunings: candidates that cannot occur in a least set given the current prefix, and candidates with too few neighbours |

Compared with the first agent's search: another order of the points (plain coordinates instead of orbits), the
symmetry test at every depth instead of the first three points, tables per triple instead of per quadruple, no
shell bounds, increasing order throughout. Common to both: the reduction to "no four on a circle, no five on a
sphere" and a greedy colouring bound on a compatibility graph.

## Replay

Everything below was run on the lab's server (6 cores, 12 GB, Ubuntu 24.04), 29 and 30 Nov 2026.

- The guide's proofs: `programs/run_small.sh`, `programs/run_split.sh 4 13 0,0,1`,
  `PLANAR_ONLY=1 programs/run_split.sh 5 18` and `6 21`, `programs/run_split.sh 3 9`. Outputs, checker reports and hashes:
  `verification/guide-2026-11-30/` (the formulas and the proofs themselves are not stored: they are rebuilt by the
  commands, the largest proof has 363 MB; SHA-256 of the side-4 formula and proof in
  `side4-13/SHA256-question-and-proof.txt`).
- The agent's programs: compiled with g++ 13.3.0 and run from scratch by the guide,
  `verification/chatgpt/2026-11-30-no5sphere/replay-guide/` (`replay.sh`, `replay.log`, `replay2.sh`,
  `replay2.log`, `orbit.log`).
  Every finished run of the agent's logs that was replayed gave the same result with the same node count:
  - `search 3 n`, n = 1..4: 1, 4, 9, 12 (110,243,303 nodes for n = 4); with targets: 70 sets in 6 classes, 9 in 2,
    618 in 33 (150,348,696 nodes);
  - `independent3`: 13,788 forbidden five-sets, 9 admissible sets of nine points, none of ten;
  - `planar5`: 17 (59,955 nodes); `planar_more 4` and `planar_more 6`: 12 and 20;
  - `cubic2 3 0 9` and `cubic2 4 0 12`: every root exhausted (387 and 143,422 nodes); `cubic2 3 0 8` and
    `cubic2 4 0 11`: sets found; the strict mode likewise (`3 1 9`, `4 1 12` exhausted; `3 1 8`, `4 1 11` found);
  - **n = 5, 18 points:** `cubic2plus 5 0 18 1 10`: roots 1 to 9 exhausted, 10,080,836 nodes (421 s here);
    root 0 in three ranges of the second point, each run whole here: 1..11 (`cubic2plus`, 33,949,784 nodes,
    1,375 s), 12..19 (`cubic2resume`, 10,148,228 nodes), 20..124 (`cubic2resume`, 2,907,932 nodes). The agent's
    own run of the first range was part of a longer run that was interrupted later, so it has no final count
    to compare with; the other counts are equal to the agent's;
  - `orbit_integer.py 5 6`: 23 and 29;
  - the planar controls `circle2 2 n 0 s` for n = 1..7, circles only and circles or lines: 1, 3, 5, 7, 9, 11, 14
    in both readings, the seven terms of A395821 quoted in the task.
  Not replayed: the strict searches for n = 5 (C(5) ≤ 16) and `greedy6`.
- The second agent's programs: compiled with g++ 13.3.0 and run from scratch by the guide with his own script
  (`verification/chatgpt/2026-11-30-nonplanar18/replay-guide/`: `replay.sh`, three logs, `replay-controls.log`).
  The controls gave 984 and 22, 24,288 and 506, none of nine and none of twelve, and a set of 15 points for n = 5.
  All 1,953 parts for n = 5, 18 points were replayed; `compare_replay.py` finds every part of the ledger in the
  logs, no other part, every node count equal (464,020,460 in all) and no solution
  (`replay-guide/ledger-and-comparison.txt`).

## Not covered

- **a(5) ≤ 17, the non-planar half, has no machine-checked proof.** It rests on two exhaustive searches written
  separately by two ChatGPT agents, both read and replayed whole by the guide. Both use the same reduction and the
  same kind of bound (a greedy colouring), and the second agent's blindness to the first program rests on its
  instruction. The guide's SAT method does not reach this case.
- "Largest non-planar set" at n = 4 (11): the two agents' searches, no proof of the guide's. At n = 5 it is known
  only to lie between 15 and 17. C(4) ≤ 11 is the first agent's program only (replayed), C(5) ≤ 16 the first
  agent's program only (read, not replayed). (C(3) = 8 and the non-planar 8 at n = 3 are also covered by the guide's proofs: C(3) ≤ 8 directly, and no
  non-planar set of 9 points for n = 3 by question A with K = 9.)
- a(6): only bounds. In a plane 20 is the most (the guide's proofs and the agent's search agree). The upper bound
  29 is the agent's orbit argument, read and replayed by the guide, not re-derived by a second program.
- The numbers of maximum sets (70, 9, 618 and their classes) are the first agent's, and 24,288 (506 classes) the
  second agent's; the guide replayed the programs and counted independently only the 984 sets for n = 3.
- The DRAT proofs were checked by drat-trim, not by a formally verified checker.
- The plain question A for n = 4 without the symmetry step was not solved (stopped after about 47 minutes), nor
  was the whole question for n = 4, K = 13 (stopped after four hours); the two-case proof replaces both.

## Guide's independent check

- Wrote `programs/` from the definition before reading the agent's programs; obtained a(2), a(3), a(4), the planar
  half of a(5) and C(3) as checked refutations, and wrote `verification/audit/` to audit the formulas.
- Tested every witness, the agent's included, from the definition with his own functions (36 sets in the agent's
  two files, 13 in `data/witnesses.json`): all accepted.
- Read `search.cpp`, `independent3.cpp`, `planar5.cpp`, `planar_more.cpp`, `round2/cubic2.cpp`,
  `round2/make_variants.py`, `orbit_integer.py`, and the two witness checkers line by line: the circle and sphere
  formulas, the completion tables, the invariant of the compatibility graph, the colouring bound, the canonical
  prefix argument, the peeling steps and the splitting of root 0 into ranges of the second point. Found no error.
  Not read: `nonplanar5.cpp` and `greedy6.cpp` (the first is superseded by round 2, the second only finds sets,
  which are checked separately).
- Replayed the first agent's programs from scratch (see Replay).
- Read the second agent's `search.cpp`, `search_parts.cpp` and `search_prefix.cpp` line by line, and went through
  the proof of its candidate filter step by step (a candidate whose image under a symmetry falls before the first
  difference between the prefix and its image, or exactly on it when the next difference lies in the image,
  cannot belong to a least set). Found no error. Its driver scripts were not relied on: the guide's replay uses
  his own script, his own check of the ledger and his own comparison of the logs.
- Replayed the second agent's search whole: 1,953 parts, node counts equal, no solution.
- Counted the forbidden circles and spheres for n = 3, 4, 5 with his own program: equal to the first agent's sums.

## Verdict

`complete` for the claim, a(1) = 1, a(2) = 4, a(3) = 9, a(4) = 12, a(5) = 17 (30 Nov 2026). For n ≤ 4: two
producers, two methods, the guide's proofs machine-checked. For n = 5: the witness tested from the definition; the
planar half proved twice (the guide's 45 checked refutations, the first agent's search); the non-planar half
established by two separately written exhaustive searches, each read and replayed whole by the guide. It is a
computational result with replayable programs, not a formal proof; the limits are listed under "Not covered".
