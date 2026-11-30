I’ll build an exact-arithmetic geometric classifier, enumerate the forbidden configurations, and solve the resulting extremal problems. I’ll also check repository access and preserve runnable code, witnesses, and proof logs.

Fetched repository rules

Planned an exact search and refined geometric constraints

Chose a search strategy

Strengthened nonplanar bounds

Developed and monitored geometric sphere searches with subset counting

The planar $5\times5\times5$ subproblem is now solved exactly: its maximum is 17. To determine whether 17 is also the full three-dimensional maximum, I’m exhausting the nonplanar case with the additional restriction that a nonplanar admissible set cannot contain four concyclic points.

Created branch for file delivery

Checked logs, search bounds, and C++ file integrity hashes

Created geometric search files and independent subset verification code

Checked current time and job status

Computed and optimized exact planar and spherical search bounds

Verified sphere packing bounds, search results, and orbit constraint initialization

The independent $n=3$ check and all seven OEIS control terms have passed. For $n=5$, eight of the ten symmetry-root branches have been ruled out at size 18; the two hardest branches are still being searched. I’m also establishing a rigorous bound for $n=6$.

Delivered a faster solver

Checked nonplanar search progress, optimized pruning, and verified logs

Implemented and verified fast orbit pattern searches for target23

Created orbit and planar cubic grid enumeration code

Reviewed nonplanar code and logs

Uploaded and fetched updated nonplanar search source file

Checked job logs, witness verification, and solver progress

Added witnesses, verifier logs, and fetched independent checker script

Compiled verification logs and prepared the suffix search report

Created verified computational reports and hashed uploaded logs

Computed source hashes and checked process status

Verified SHA-256 hashes, generated manifest, and prepared pull request

# **REPORT — No five cospherical points in a cubic grid**

****Project:**** Athanor Lab — independent computation under `RULES.md`, §4a ****Idea credited to:**** Aleksei Kudriashov, task dated 30 November 2026 ****Arithmetic:**** Exact integers throughout. ****Prior-art search:**** None performed, as requested.

## **1. First four terms**

The first exhaustive computation has completed successfully.

Exact initial terms, starting at n = 1

# **1, 4, 9, 12**

| $n$ | $a(n)$ | Status |
| --- | --- | --- |
| 1 | 1 | Exact |
| 2 | 4 | Exact |
| 3 | 9 | Exact |
| 4 | 12 | Exact |

In particular, the first two nontrivial computational results are

$$
\boxed{a(3)=9,\qquad a(4)=12.}
$$

## **2. Definition and geometric verification**

I implemented the sphere condition using the equation

$$
2c\cdot(p_i-p_0)=\|p_i-p_0\|^2,
$$

where $c$ is the sphere centre relative to $p_0$.

All five geometric observations in the task are correct:

- A line intersects a positive finite-radius sphere in at most two points.
- The intersection of a sphere with a plane containing five distinct points of that sphere is a circle.
- The centres of spheres through a fixed circle lie on its perpendicular central axis. Any point outside the circle's plane determines exactly one such sphere.
- The five-point determinant test alone is insufficient because it also vanishes for coplanar configurations that are not concyclic.
- The eight vertices of the unit cube belong to a single sphere.

The program separately generates circles from noncollinear triples and spheres from affinely independent quadruples. Centres are represented by integer numerators and denominators; membership is tested by integer equality. No floating-point geometric predicates are used.

This handles the coplanarity trap explicitly.

## **3. Counts of maximum sets**

The exhaustive enumeration also produced the requested orbit counts. Two sets are identified if they are related by a coordinate permutation and independent coordinate reflections — the full group of 48 cube symmetries.

| $n$ | Maximum size | All maximum sets | Up to symmetry |
| --- | --- | --- | --- |
| 1 | 1 | 1 | 1 |
| 2 | 4 | 70 | 6 |
| 3 | 9 | 9 | 2 |
| 4 | 12 | 618 | 33 |

## **4. Control against OEIS A395821**

The same circle-generation routine was used in two dimensions, changing the forbidden cardinality from five to four.

| $n$ | Computed | Supplied OEIS value | Comparison |
| --- | --- | --- | --- |
| 1 | 1 | 1 |  |
| 2 | 3 | 3 |  |
| 3 | 5 | 5 |  |
| 4 | 7 | 7 |  |
| 5 | 9 | 9 |  |
| 6 | 11 | 11 |  |
| 7 | 14 | 14 |  |

****No disagreements: 7 out of 7 terms match.**** The reference values are those supplied in the task, not retrieved from the literature.

## **5. Independent control for** $n=3$

A separately written C++ program uses integer matrix elimination rather than sphere or circle construction. It examines all $2^{27}=134,217,728$ subsets.

For five points, it compares the rank of the coefficient matrix of the sphere equations with that of the augmented matrix. For larger sets, it uses the hereditary property: a set is admissible exactly when all its immediate subsets are admissible.

| Cardinality | Admissible sets |
| --- | --- |
| 4 | 17,550 |
| 5 | 66,942 |
| 6 | 116,104 |
| 7 | 43,668 |
| 8 | 1,077 |
| 9 | 9 |
| 10–27 | 0 |

The independent program confirms both **$a(3)=9$** and ****exactly nine maximum sets****. It shares neither source code nor precomputed geometric configurations with the first program.

## **6. Extension beyond the first four terms**

The computations establish the following additional results, with the nonplanar searches still being extended:

| $n$ | Proven lower bound | Proven upper bound | Maximum restricted to a plane |
| --- | --- | --- | --- |
| 5 | 17 | 21 | 17 |
| 6 | 20 | 29 | 20 |

The planar maxima were obtained by enumerating planes up to cube symmetry and solving the resulting no-five-concyclic problem on each plane.

The general upper bounds use the ten point orbits of the cube. Every orbit lies on a sphere centred at the cube centre, except for the singleton centre itself. Hence each orbit has occupancy at most four. Summing sphere and smaller-cube inequalities over all 48 symmetries gives exact integer inequalities in the orbit occupancies.

For $n=5$, I enumerated all 3,906,250 possible occupancy vectors. For $n=6$, I enumerated all 9,765,625. This initially established upper bounds of 23 and 29 respectively. The subsequent geometric search eliminated every possible set of size 22 in the $n=5$ grid, improving that upper bound to 21.

## **7. Explicit witnesses**

The following notation gives all coordinates of the witnesses compactly.

**$n=1$**:**** $\{(0,0,0)\}$.

**$n=2$**:**** $\{(0,0,0),(0,0,1),(0,1,0),(0,1,1)\}$.

**$n=3$**:**** The complete nine-point plane

$$
S=\{(0,y,z):0\le y,z\le2\}.
$$

**$n=4$**:**** Twelve points in the diagonal plane $x=y$.

| $x=y$ | Selected $z$ |
| --- | --- |
| 0 | 0, 1, 2, 3 |
| 1 | 0, 1, 2, 3 |
| 2 | 0, 3 |
| 3 | 0, 3 |

**$n=5$**:**** Seventeen points in the plane $y+z=4$. Each entry below represents the point $(x,y,4-y)$.

| $x$ | Selected $y$ |
| --- | --- |
| 0 | 0, 1, 3, 4 |
| 1 | 0, 1, 2 |
| 2 | 0, 1, 3 |
| 3 | 2, 3, 4 |
| 4 | 0, 1, 3, 4 |

**$n=6$**:**** Twenty points in the plane $y+z=5$, with coordinates $(x,y,5-y)$.

| $x$ | Selected $y$ |
| --- | --- |
| 0 | 0, 1, 2, 3, 4, 5 |
| 1 | 0, 1, 2 |
| 2 | 3, 4, 5 |
| 3 | 0, 1, 2 |
| 4 | 1, 3, 5 |
| 5 | 0, 5 |

Every witness passed a separate integer-rank consistency checker, including all 15,504 five-point subsets of the twenty-point witness.

## **8. Machine and execution times**

| Parameter | Value |
| --- | --- |
| Processor | AMD EPYC 9V74 |
| Logical CPUs | 5 |
| CPU quota | 4 cores |
| Container memory limit | 4 GiB |
| Compiler | GCC 14.2.0 |
| Arithmetic | Integer |
| Session duration | Approximately 21 minutes |

Selected measured runtimes:

| Computation | Wall time |
| --- | --- |
| Exact $a(3)$ | Under 0.01 s |
| Exact $a(4)$ | 5.13 s |
| Maximum-set enumeration, $n=4$ | 7.40 s |
| Independent $n=3$ computation | 0.63 s |
| OEIS control, $n=7$ | 0.41 s |
| Planar maximum, $n=5$ | 0.02 s |
| Planar maximum, $n=6$ | 0.75 s |
| Integer orbit bounds, $n=5,6$ | 3.34 s |
| Size-22 exclusion, hardest root | 21.05 s |

## **9. Repository delivery**

## **Draft pull request #1**

iwasborninbali/athanor-oeis

Successfully pushed and verified

[Open draft pull request](https://github.com/iwasborninbali/athanor-oeis/pull/1)

[REPORT.md](https://github.com/iwasborninbali/athanor-oeis/blob/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result/REPORT.md)

Mathematical arguments and replay commands

[Complete result directory](https://github.com/iwasborninbali/athanor-oeis/tree/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result)

Original programs, witnesses, logs and checkpoint

[MANIFEST.sha256](https://github.com/iwasborninbali/athanor-oeis/blob/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result/MANIFEST.sha256)

All ten payload files read back and SHA-256 verified

Branch: `chatgpt/2026-11-30-no5sphere`

Commit:

`f9503423cfd48792e42a130be09686ebaa29cf97`

No push to `main`. No workflows, third-party code, literature search or OEIS submission.

## **10. Checkpoint for continuation**

Size-21 exclusion for n = 5

9 of 10 root branches completedThe remaining root is the hardest; 90% of roots does not mean 90% of computational work.

- ****Finished:**** Exact terms through $n=4$, maximum-set counts, both controls, planar maxima through $n=6$, and the stated upper and lower bounds.
- ****Checkpointed:**** At target 21, root 0, second-point indices 1–6 have been exhausted.
- ****Running:**** Nothing. Computations were stopped at the checkpoint.
- ****Next:**** Complete the size-21 exclusion, descend towards size 18, and try to close the gap for $a(5)$.

The resume command, after regenerating the orbit patterns as documented, is:

```
./nonplanar5 21 0 1 7 125 patterns21.txt
```

****Limitations:**** The results are replayable exhaustive computational proofs, not formally machine-verified certificates. The exact values for $n=5,6$ remain unresolved. No cubic-grid computation for $n\ge7$ has yet been performed. The lab guide's independent review remains necessary under `RULES.md`.

The sequence established in this session is therefore

$$
\boxed{1,\ 4,\ 9,\ 12,\ [17,21],\ [20,29],\ldots}
$$

where brackets denote proved intervals, not exact terms.
