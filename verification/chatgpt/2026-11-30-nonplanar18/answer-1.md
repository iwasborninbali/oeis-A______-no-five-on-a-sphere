I’ll read only the permitted rules file, then implement the search and a separate checker from the mathematical definition. I’ll run the controls first and preserve source code, logs, and completed-part records before tackling G₅.

Reviewed Athanor OEIS contribution rules

Optimized search and refined geometric pruning

Checked installed SAT solver libraries

The permitted `RULES.md` was accessible through GitHub. I have read it and no other repository file. The search will distinguish finite spheres from planes using exact linear equations, and use pairwise compatibility bounds to reduce the enumeration.

Estimated, ran, and inspected nonplanar search experiments

The first control runs agree with the supplied values: G₃ has 984 sets of size 8, and G₄ has 24,288 sets of size 11. The symmetry-weighted counts match both totals, and the next sizes returned zero. I’ll now check the witnesses independently and work on G₅.

Ran parallel background G5 searches and checked progress and results

Created branch from main

Checked progress and optimized G5 search

Verified source hashes and system resources

Created and fetched verification and checker source files

Inspected log contents, compressed control logs, and verified hashes

Fetched and recorded push verification logs for nonplanar graphs

Verified implementation details

Used container tool

Verified geometry masks and parallel search logs

Created verification reports, SHA256 manifests, and reproducibility logs

Checked search progress and implemented SHA-256 readback verification

Accelerated verification

Checked search status and verified smaller control enumerations

Extracted logs and compact control arrays

Verified nonplanar configurations and uploaded updated compact control logs

Split exhaustive runs

Checked p1 completion status

Checked search progress through parallel validation and process logs

Added fine-grained search partition wrapper and prepared compact split logs

Extracted structured split-control logs

Verified split-control logs and branch results

Checked run status and terminated search jobs

Generated concise parts report and counts

Verified nonplanar graph results and uploaded compact verification logs

Created concise report with manifest and SHA verification

Created and fetched partial verification report manifest

Verified manifest and file SHA256 hashes

Created draft PR for partial no-five-on-a-sphere verification

Verified remote SHA256 manifest and file hashes

# **Independent recount — interim report**

The two smaller-grid controls agree with your stated values. The symmetry self-check also agrees exactly in both cases.

| Test | Result | Status |
| --- | --- | --- |
| G₃ maximum | 8 | Confirmed |
| G₄ maximum | 11 | Confirmed |
| G₅ existence at size 15 | Yes | Witness checked |
| G₅ nonexistence at size 18 | — | Not yet established |

I read only `RULES.md` from the Athanor repository. I wrote the search and separate checker independently, without consulting the existing implementation, literature, or web search.

## **1. Symmetry self-check**

| Grid | Without symmetry | Orbit representatives | Orbit-weighted total |
| --- | --- | --- | --- |
| G₃, size 8 | 984 | 22 | 984 |
| G₄, size 11 | 24,288 | 506 | 24,288 |

The exhaustive searches at size 9 in G₃ and size 12 in G₄ both returned zero solutions.

## **2. Independently checked witnesses**

All three required existence controls passed the separate checker.

****G₃ — 8 points****

```
(0,0,0) (0,0,1) (0,0,2) (0,1,1)
(0,2,0) (1,1,1) (2,0,1) (2,2,2)
```

****G₄ — 11 points****

```
(0,0,0) (0,0,1) (0,0,2) (0,0,3)
(0,1,1) (0,3,1) (1,1,1) (2,2,0)
(2,3,0) (3,1,2) (3,3,3)
```

****G₅ — 15 points****

```
(0,0,0) (0,0,1) (0,0,2) (0,0,3) (0,0,4)
(1,2,1) (1,3,4) (1,4,1) (2,2,3) (2,3,4)
(3,1,2) (3,4,4) (4,1,3) (4,2,0) (4,3,0)
```

| Witness | Five-subsets tested | Non-planar | Admissible |
| --- | --- | --- | --- |
| G₃ | 56 | Yes | Yes |
| G₄ | 462 | Yes | Yes |
| G₅ | 3,003 | Yes | Yes |

The checker uses integer row elimination to compare the coefficient and augmented ranks of the sphere equations. It shares no code with the search.

## **3. Exhaustive method and pruning proofs**

The search uses exact signed 64-bit geometric arithmetic and 128-bit point masks. It does not use a vanishing determinant as a sufficient sphere test.

The implemented pruning rules are:

| Rule | Why it is safe |
| --- | --- |
| Reject four concyclic points | A sphere through their circle and any fifth point outside its plane always exists. |
| Reject five cospherical points | Direct violation of admissibility. Sphere masks are constructed using noncoplanar quadruples and exact center equations. |
| Pairwise compatibility graph | Every deleted edge represents a forbidden subset involving already selected points. |
| Remaining candidate count | An extension cannot contain more points than remain available. |
| Greedy graph coloring | An extension must form a clique, which contains at most one vertex from each independent color class. |
| Canonical symmetry prefixes | Every sorted prefix of the lexicographically least set in an orbit must itself be lexicographically least. |

The full algebraic derivations and completeness proofs are included in `REPORT.md`.

## **4. N₅ checkpoint**

Completed independent parts

# **86 / 108**

PartialExhausted DFS nodes

# **73,232,612**

Remaining parts

# **22**

Points are numbered by $25x+5y+z$. The original partition fixes the lowest point ID; the two largest parts were subsequently refined by the second-lowest ID.

| Part | Exhausted nodes |
| --- | --- |
| 2 | 23,561,531 |
| 6 | 9,336,210 |
| 7 | 564,030 |
| 12 | 9,249 |
| 31 | 2,387 |
| 32 | 413 |
| 37 | 11 |
| 62 | 1 |

All these parts returned zero solutions.

| Refined region | Exhausted | Pending |
| --- | --- | --- |
| First ID 0 | 26 | 8 |
| First ID 1 | 52 | 14 |

Every refined part is individually recorded in `parts.tsv`. The remaining parts are disproportionately expensive, so the percentage of completed parts should not be interpreted as the percentage of computation completed.

## **5. Machine and execution**

| Parameter | Value |
| --- | --- |
| Processor | Intel Xeon Platinum 8573C |
| Visible logical CPUs | 5 |
| CPU quota | 4 cores |
| Container memory limit | 4 GiB |
| Compiler | GCC 14.2.0 |
| Checker | Python 3.13.5 |
| G₅ sphere table | 635,500,000 bytes |

Both original large subtrees ran for 752.99 seconds before interruption. Neither was marked exhausted. The finer partition uses the unchanged search algorithm and independently reproduces both smaller-grid orbit counts.

## **6. Repository delivery**

**[**Draft pull request #1**](https://github.com/iwasborninbali/oeis-A______-no-five-on-a-sphere/pull/1)**

Independent recount — partial checkpointDraft

Branch: `chatgpt/2026-11-30-nonplanar18`

All 26 files were pushed under the requested directory, including the programs, raw logs, checkpoint, report and manifest. All were read back, with matching Git blob hashes and contents. The local SHA-256 manifest passed; the remote manifest's SHA-256 also matched. An additional SHA-256 readback pass over every remote file encountered the connector's tool-call limit.

****SHA-256 of MANIFEST.sha256:****

`607629594770a8064cc1c3bf743858a2448b0b9fef32f0c45c60ba1b8c98037c`

No changes were made to `main`. No workflows or third-party code were added.

## **7. Remaining work**

The saved checkpoint permits continuation with these two commands:

```
./search_parts 5 18 0 1 9
./search_parts 5 18 1 2 17
```

They cover exactly the 22 remaining canonical parts. Interrupted subparts will be restarted whole.

****Verdict: PARTIAL.**** N₃ and N₄ are confirmed, all existence controls passed, and both symmetry self-checks agree. N₅ remains unproved by this independent computation.

No computation remains running. The checkpoint is saved locally and on GitHub, ready for continuation.
