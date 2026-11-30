# OEIS candidate (no A-number yet): points of the cubic grid with no five on a sphere

<!-- oeis-status:begin -->
**OEIS status: not submitted; no A-number yet** (lab registry, 30 Nov 2026).

- A______, maximum number of points of the n X n X n grid with no five on a sphere (a plane is not a sphere): **verified** (2026-11-30: a(5) = 17 confirmed: a second, separately written exhaustive search by a second ChatGPT agent (1,953 parts, 464,020,460 nodes, no non-planar set of 18 points), read, its ledger checked and replayed whole by the guide; certificate complete for n = 1..5). Certificate: complete.

Rules and the full registry: [athanor-oeis](https://github.com/iwasborninbali/athanor-oeis/blob/main/REGISTRY.md).
<!-- oeis-status:end -->

## Definition

For n ≥ 1, a(n) is the largest size of a set S of points of the grid {0, ..., n−1}^3 such that no five points of S
lie on a common sphere. A sphere has positive finite radius; a plane is not a sphere. The offset is 1.

Two points fix a line, three a plane, four a sphere: "no three in line" and "no four in a plane" are classical
questions on grids, and this is the next step of the ladder. The idea is Aleksei Kudriashov's (30 Nov 2026), reached
without knowledge of the literature; the question itself was already posed in print (see "Prior art and credit").

## Terms / result

| n | a(n) | status |
|---:|---:|---|
| 1 | 1 | exact |
| 2 | 4 | exact |
| 3 | 9 | exact |
| 4 | 12 | exact |
| 5 | 17 | exact |
| 6 | 20 ≤ a(6) ≤ 29 | bounds |

All the largest sets found so far lie in one plane. Two companions were computed on the way:

| n | largest set **not in one plane** | C(n): no five on a sphere **or on a plane** |
|---:|---:|---:|
| 3 | 8 | 8 |
| 4 | 11 | 11 |
| 5 | 15 to 17 | 14 to 16 |
| 6 | not computed | at least 17, at most 24 |

C(n) is the variant studied in the literature (a plane counts as a degenerate sphere). `CERTIFICATE.md` says for each
number who computed it, how it was checked and what is still a report. `data/terms.txt` holds the terms,
`data/witnesses.json` the point sets behind every lower bound.

## How it was obtained

One elementary lemma organises everything: **if four points of an admissible set lie on a circle, the whole set lies
in the plane of that circle** (the spheres through a circle pass through every point outside its plane, so the four
points and any point outside the plane would be five points on a sphere). So an admissible set is of one of two kinds:

- it lies in one plane P, and then the only condition is "no five points on a circle of P";
- it does not lie in a plane, and then it has no four points on a circle and no five on a sphere.

**The guide's proofs (n ≤ 4, and the planar half for n = 5, 6).** Each question "is there a set of K points" is
written as a Boolean formula from the definition (`programs/spheres.py`, `programs/split4.py`), refuted by the SAT
solver CaDiCaL, and the refutation (a DRAT proof) is checked by the independent checker drat-trim. For n = 4 the
non-planar question uses one symmetry step: the 64 points fall into four orbits of the cube's symmetries, each orbit
on one sphere about the centre, so a set of 13 points meets every orbit and one of its points can be moved to
(0, 0, 1). Every formula was then audited clause by clause by a second program that shares no code with the first
(`verification/audit/`).

**A ChatGPT agent's searches (all n ≤ 5, the bounds for n = 6).** An agent working in its own container wrote
exhaustive searches from the definition (`verification/chatgpt/2026-11-30-no5sphere/`): a plain search without
symmetry for n ≤ 4, a search over all planes, and for n = 5 a clique search with colouring bounds and a symmetry
reduction on the first three points. The guide read the programs and ran them again from scratch.

**A second agent's search (the non-planar case for n = 5).** A second agent, told to read nothing but its task,
wrote its own search of "no set of 18 points outside a plane" (`verification/chatgpt/2026-11-30-nonplanar18/`):
1,953 parts, 464,020,460 nodes, no solution. The guide read it, checked that the parts cover every case, and
replayed all of it with equal node counts.

## Verification

See `CERTIFICATE.md`; the verdict is `complete` for a(1) to a(5). In short: a(1) to a(4) are established twice, by
different methods and different authors, and the guide's proofs are machine-checked refutations. For a(5) = 17 the
witness and the planar case are checked twice, and the statement "no set of 18 points outside a plane" is
established by two exhaustive searches written separately by two agents, both read and replayed by the guide. That
last statement has no machine-checked proof; the certificate lists this and the other limits.

## Prior art and credit

The problem is known. Erdős and Purdy asked the planar question (no four on a circle); Thiele (1995) gave the first
bounds in the plane and in higher dimension; the literature's three-dimensional problem "no five on a sphere" counts
a plane as a degenerate sphere (C(n) above: PatternBoost, arXiv:2411.00566; Georgiev, Gómez-Serrano, Tao and Wagner,
arXiv:2511.02864, Problem 6.60). The variant of this repository, planes allowed, is posed in the concluding remarks
of A. Suk and E. P. White, *A note on the no-(d+2)-on-a-sphere problem*, arXiv:2412.02866, with asymptotic bounds.
Exact values of a(n) beyond n = 2 were not found in the sources and queries listed in `PRIOR-ART.md` (search of
30 Nov 2026). The related planar entry in the OEIS is A395821.

## Reproduce

Python 3, CaDiCaL (1.7.3 here), drat-trim, and g++ for the agent's programs. On the lab's server the side-4 proof
took about 35 minutes to find and 95 minutes to check; everything else takes minutes.

```sh
export DRAT_TRIM=/path/to/drat-trim
programs/run_small.sh small                      # n = 2, 3: whole questions, refuted with checked proofs
programs/run_split.sh 4 13 0,0,1                 # n = 4: 18 planar questions and the non-planar one
PLANAR_ONLY=1 programs/run_split.sh 5 18         # n = 5: the 45 planar questions
PLANAR_ONLY=1 programs/run_split.sh 6 21         # n = 6: the 72 planar questions
programs/run_split.sh 3 9                        # n = 3: nine points only in a plane
python3 verification/audit/orbits.py 4 13 0,0,1  # the orbit facts behind the symmetry step
python3 verification/audit/audit_cnf.py 4 13 programs/split_4_13/A_sym.cnf
python3 verification/audit/audit_planes.py 4 13 programs/split_4_13
python3 verification/audit/audit_planes.py 5 18 programs/split_5_18_planar
python3 verification/audit/check_witnesses.py data/witnesses.json
```

The first agent's programs: `verification/chatgpt/2026-11-30-no5sphere/replay-guide/replay.sh` and `replay2.sh`
hold the exact commands of the guide's replay (run from a directory with the agent's sources, `round2/` copied as
`r2/`), and the logs beside them the output. The second agent's:
`verification/chatgpt/2026-11-30-nonplanar18/replay-guide/replay.sh`, then

```sh
python3 verification/audit/check_ledger.py 5 verification/chatgpt/2026-11-30-nonplanar18/result/parts.tsv
python3 verification/audit/compare_replay.py PARTS.tsv LOG...     # the ledger against the replay's logs
g++ -O2 -std=c++17 verification/audit/geometry_sums.cpp -o geometry_sums && ./geometry_sums 5
```

## Licence

Code: MIT. Data, results and text: CC BY 4.0. See `LICENSE.md`.
