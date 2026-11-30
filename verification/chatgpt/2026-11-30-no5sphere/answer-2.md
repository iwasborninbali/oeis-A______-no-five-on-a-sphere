I’ll first replay the existing computations, since the corrected planar definition makes the distinction between circles and lines important. Then I’ll run the stricter cubic variant and the nonplanar searches, retaining any unfinished proof branches as explicit checkpoints.

Optimized candidate search

Planned heuristic verification

Improved proof search

Inspected and optimized nonplanar graph searches and monitored performance

The new cubic search has excluded every nonplanar nine-point set for $n=3$ and every nonplanar twelve-point set for $n=4$. It has also found nonplanar sets of sizes 8 and 11. The $5^3$ proofs are the expensive part; those searches are underway.

Strengthened upper bounds

Checked exact nonplanar sphere bounds

The fourteen-point witness for $C(5)$ passes an independent integer-rank check of all 2,002 five-point subsets. The upper-bound search for $C(5)$ is progressing through the corner-root branches; I’m also trying a construction for $C(6)$.

Refined search pruning

Enhanced exact pruning

Structured exact enumeration

Analyzed and optimized geometric searches, reviewed solver results, and prepared updates

Organized exact enumeration

Checked progress and ran cubic geometric clique searches

Created and fetched the exact cubic search source file content

Verified hashes, compared patches, and ran the optimized solver

Created geometric search variants, stability checks, and greedy cospherical construction analyses

Checked progress, updated reports, generated constraints, and verified logs

Searched Target 20 root and checked A18/C17 suffix bounds progress

Pushed witnesses, updated variant scripts, and fetched Round 2 witnesses

Checked progress logs, ran verification, and updated witnesses

Updated cospherical variants, search scripts, and witness files

Checked A18 suffix and launched C17 splits and timing

Verified C17 time budget and created Round 2 report

Computed grid sphere configurations and updated cospherical search report

Checked C17 proof logs and process status

Updated reports and compacted verified run logs

Updated manifests, reports, verification hashes, results, and pull request description

# **REPORT — Second computation**

## **1. Corrected planar control**

Both planar variants have now been computed independently of any published constructions, using exhaustive subset search and exact integer geometry.

| $n$ | No four concyclic | No four concyclic or collinear | A395821, supplied values |
| --- | --- | --- | --- |
| 1 | 1 | 1 | 1 |
| 2 | 3 | 3 | 3 |
| 3 | 5 | 5 | 5 |
| 4 | 7 | 7 | 7 |
| 5 | 9 | 9 | 9 |
| 6 | 11 | 11 | 11 |
| 7 | 14 | 14 | 14 |

****Both variants agree through** $n=7$**.**** There is no disagreement with the supplied values of A395821.

The first reply computed the ****circle-only**** variant. Its numerical agreement with A395821 was therefore genuine but did not, by itself, verify the entry's full definition.

In the new computation, the stricter variant additionally generates every grid line containing at least four points and imposes a capacity of three points on it. The two searches otherwise use the same exact circle predicate.

Although their maxima coincide for these seven terms, their families of admissible sets differ. For example, four consecutive points on a grid row are admissible in the circle-only variant but forbidden in A395821.

## **2. Stricter cubic variant** $C(n)$

The initial four terms have been established, and a fourteen-point witness has been found for $n=5$.

| $n$ | Computed result so far | Literature value supplied | Status |
| --- | --- | --- | --- |
| 1 | 1 | — | Exact |
| 2 | 4 | — | Exact |
| 3 | 8 | 8 | Exact; agrees |
| 4 | 11 | 11 | Exact; agrees |

For $n=3,4$, the optimality proofs are custom exhaustive searches, ****not SAT runs****. Thus no DRAT or LRAT certificates are required for these runs.

### **Exact geometric criterion**

For the stricter variant, lift every grid point to

$$
L(x,y,z)=(x,y,z,x^2+y^2+z^2).
$$

Five original points belong to a sphere or a plane exactly when their five lifted points are affinely dependent.

Unlike in the original problem, the vanishing determinant is therefore the correct complete criterion for this variant.

A further useful consequence is that a set of size at least five cannot contain four concyclic or four collinear points: their four lifted points are already affinely dependent, so adding any fifth point preserves dependence of the five-point configuration.

## **3. Original variant: when must a maximum set be planar?**

Write $B(n)$ for the largest cardinality of an admissible set of affine dimension three.

| $n$ | Original $A(n)$ | Nonplanar $B(n)$ | Are all maximum sets planar? |
| --- | --- | --- | --- |
| 3 | 9 | 8, exact | Yes |
| 4 | 12 | 11, exact | Yes |

These are strict inequalities, so the planarity of the earlier witnesses was not accidental.

The proof uses the circle-extension observation from the original brief: if a nonplanar admissible set contained four concyclic points, it would also contain a point outside their plane, producing five cospherical points.

Consequently, a nonplanar search may impose the stronger hereditary conditions of no four concyclic and no five cospherical.

Exhaustive searches under these conditions excluded cardinalities 9 and 12 for $n=3,4$, respectively. Independently checked nonplanar witnesses attain 8 and 11.

For $n=5$, the completed size-19 exclusion in the corner-root branch, combined with the completed size-18 exclusions in every other root, now establishes

$$
\boxed{17\le A(5)\le18.}
$$

This improves the previous interval $[17,21]$. The remaining size-18 exclusion is the decisive search.

## **4. Explicit witnesses for the stricter variant**

All of the following constructions were generated locally, without consulting the literature's point sets.

| $n$ | Size | Coordinates |
| --- | --- | --- |
| 1 | 1 | (0,0,0) |
| 2 | 4 | (0,0,0), (0,0,1), (0,1,0), (0,1,1) |
| 3 | 8 | (0,0,0), (0,0,2), (0,2,0), (1,2,2), (2,1,2), (0,1,1), (1,1,0), (1,1,1) |
| 4 | 11 | (0,0,0), (0,0,3), (0,3,0), (0,3,1), (2,3,3), (3,0,2), (1,3,2), (2,1,3), (3,1,1), (1,1,1), (2,2,1) |
| 5 | 14 | (0,0,0), (0,0,4), (0,4,0), (4,0,3), (1,1,4), (4,3,1), (3,1,1), (2,4,4), (0,3,2), (1,2,0), (2,0,3), (1,1,2), (3,2,3), (2,3,2) |
| 6 | 17 | (4,5,0), (3,5,4), (1,0,5), (5,1,3), (0,5,1), (0,0,0), (0,1,2), (4,2,0), (1,3,3), (5,1,4), (4,4,5), (1,0,4), (2,2,5), (4,4,3), (0,5,5), (1,2,1), (5,4,0) |

The independent checker tested every five-element subset by integer rank elimination. All witnesses passed.

The fourteen-point witness for $C(5)$ also establishes $B(5)\ge14$. A set of this size satisfying the stricter condition is necessarily nonplanar.

For $n=6$, the current rigorous interval is

$$
17\le C(6)\le24.
$$

The upper bound follows by partitioning the grid into six parallel coordinate planes, each with capacity four. The reported value 18 has not yet been independently established, and the weaker construction of size 17 does not contradict it.

## **5. The interval for** $A(5)$ **is closed**

All symmetry-reduced branches at target size 18 have now been exhausted. The seventeen-point planar witness from the first delivery supplies the matching lower bound.

Exact original sequence through n = 5

# **1, 4, 9, 12, 17**

$$
\boxed{A(5)=17.}
$$

A further construction search has also produced a ****nonplanar fifteen-point witness****:

(0,3,0) (2,3,1) (0,0,2) (0,4,4) (1,0,1) (1,4,0) (2,1,1) (4,0,0) (3,1,3) (3,2,2) (2,0,0) (4,4,4) (3,0,4) (4,3,2) (0,2,3)

 All 3,003 five-point subsets checked; affine dimension three confirmed.

Thus $15\le B(5)\le17$. The exact value of $B(5)$, and hence whether every seventeen-point maximum set must be planar, remains to be determined.

## **6. Final results of this round**

| $n$ | $A(n)$: spheres only | $C(n)$: spheres or planes | $B(n)$: nonplanar $A$ |
| --- | --- | --- | --- |
| 1 | 1 | 1 | — |
| 2 | 4 | 4 | 4 |
| 3 | 9 | 8 | 8 |
| 4 | 12 | 11 | 11 |
| 5 | ****17**** | [14, 16] | [15, 17] |
| 6 | [20, 29] | [17, 24] | Not computed |

Unbracketed values are exact. Brackets denote proved intervals.

The additional size-17 exclusion for $C(5)$ completed successfully, reducing its upper bound to 16. The reported literature value of 14 remains consistent with our computation, but optimality is not yet independently verified.

As an additional control, a separate full enumeration of all $2^{27}$ subsets for the stricter $n=3$ problem found ****144 maximum sets of size eight****, and no larger sets.

## **7. Repository delivery**

****Existing draft pull request #1****

Updated and verified

[Open pull request](https://github.com/iwasborninbali/athanor-oeis/pull/1)

[Round 2 — REPORT.md](https://github.com/iwasborninbali/athanor-oeis/blob/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result/round2/REPORT.md)

[Programs, logs and witnesses](https://github.com/iwasborninbali/athanor-oeis/tree/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result/round2)

[Updated MANIFEST.sha256](https://github.com/iwasborninbali/athanor-oeis/blob/chatgpt/2026-11-30-no5sphere/tasks/2026-11-30-no-five-cospherical/result/MANIFEST.sha256)

17 payload files across both rounds. All seven new files read back and matched against their local SHA-256 hashes.

Latest commit: `e851d75604c437916ef67d9b3d2c853db08b6d92`

The computation used the same four-core-quota, 4 GiB container and GCC 14.2.0. Computational work occupied approximately 22 minutes. Exact commands, wall times, branch coverage and mathematical justifications are recorded in the repository.

## **8. Checkpoints for the next round**

| Search target | Completed corner-root second indices | Resume from |
| --- | --- | --- |
| $C(5)\ge15$ | 1–12 | 13 |
| $C(5)\ge16$ | 1–6 | 7 |
| $B(5)\ge17$ | 1–6 | 7 |
| $B(5)\ge16$ | None completed | 1 |

The remaining symmetry roots must also be exhausted for these targets. The new resumable executable accepts explicit half-open root and second-point ranges.

****Finished:**** Both planar controls, $A(5)=17$, exact $C(1..4)$, exact $B(3),B(4)$, and the improved bounds.

****Running:**** Nothing. All processes have been stopped.

****Next:**** Close $C(5)\in[14,16]$ and $B(5)\in[15,17]$, then pursue the reported eighteen-point construction and optimality for $C(6)$.

The main result of this round is the fifth exact term of our original sequence:

$$
\boxed{1,\ 4,\ 9,\ 12,\ 17.}
$$

No literature search, third-party constructions, SAT solver, push to `main`, or OEIS submission was involved. The computational proofs remain subject to the lab guide's independent review and replay.
