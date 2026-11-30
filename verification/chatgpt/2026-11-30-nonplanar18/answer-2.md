I’ll check the saved checkpoint and source hashes first, then resume only the unfinished canonical regions. If a region is too large, I’ll split it into disjoint prefixes and record those in the same checkpoint and draft PR.

Optimized the search

Strengthened pruning and refined symmetry pruning

Optimized and verified canonical graph enumeration search implementations

The local checkpoint is intact: all 25 manifest entries passed verification. I’ve added two safe speed-ups to the continuation search—cached symmetry images with a necessary candidate filter, and clique-degree pruning. The modified search reproduces both smaller-grid orbit totals. I’ll now run the remaining regions as three-point prefixes, which will make interruptions cheaper.

Audited the checkpoint

Analyzed distributed canonical prefix search performance and bounds

The first three-point parts have finished with zero solutions, including the low-ID prefixes `0:1:2` and `0:2:3`. I’ve enumerated 1,867 canonical triples under the 22 unfinished pairs; every canonical 18-point set in those regions has exactly one of these triples as its first three IDs.

Audited continuation partition coverage and inspected exhaustion checkpoints

Monitored completion status

Checked generation logs and optimization progress

Benchmarked clique-pruning search and checked progress and file hashes

Verified source files, created search scripts, and pushed progress

Monitored test progress and results

Verified clique controls and hashing logs

Transferred verification artifacts, source files, logs, benchmarks, and control records

Checked computation status and progress

Verified repository artifacts and compressed worker logs

Created verification logs and fetched triple parts for hash comparison

Encoded worker logs into verified chunks

Verified reconstructed triple parts

Computed compact triple chunk diffs

Fetched and recorded W3 triple-parts nonplanar verification logs

Checked log times and verification status

Verified logs and finalized verification reports and manifests

Generated final exhaustive computation report

Verified report manifests, updated checksums, and reconciled SHA256 hashes

Fetching Corrected Final Search Batch

# **N₅ — exhaustive search completed**

****Confirmed: there is no non-planar admissible set of 18 points in the** $5\times5\times5$ **grid.****

All remaining regions from the previous checkpoint have now been exhaustively searched. No counterexample was found.

# **1,953 / 1,953**

CompleteCompleted DFS nodes

# **464,020,460**

18-point solutions

# **0**

Unfinished parts

# **0**

Continuation wall time

# **376.23 s**

## **1. Final results**

| Claim | Verdict |
| --- | --- |
| N₃: maximum is 8 | Confirmed |
| N₄: maximum is 11 | Confirmed |
| N₅: no non-planar admissible 18-point set | Confirmed |
| G₅: existence of a 15-point set | Confirmed |
| G₃ symmetry self-check | 984 = 984 |
| G₄ symmetry self-check | 24,288 = 24,288 |

The independent computation is complete. The lab's human review and certificate acceptance under section 4a remain separate steps.

## **2. Completed partition**

| Region | Exhausted parts | DFS nodes |
| --- | --- | --- |
| Previous checkpoint | 86 | 73,232,612 |
| Refined continuation | 1,867 | 390,787,848 |
| ****Total**** | ****1,953**** | ****464,020,460**** |

The 22 formerly pending pairs were refined into 1,867 canonical three-point prefixes. Every one was run from start to completion.

****Coverage proof:**** Every sorted prefix of a canonical set is itself canonical. Replacing a prefix by all its canonical one-point extensions therefore preserves complete coverage. Distinct leaf prefixes are incomparable, so no canonical 18-point set belongs to two parts. The separate partition audit in `checkpoint.py` checked these properties successfully.

No interrupted computation or duplicate benchmark contributes to the final counts.

## **3. Additional pruning**

The original exact geometric implementation remains unchanged. The continuation introduced three improvements, with proofs recorded in `REPORT.md`:

- ****Cached symmetry images:**** the original canonicality test, evaluated without repeatedly transforming every selected point.
- ****Canonical candidate filtering:**** eliminates candidates whose transformed images would make every possible completion noncanonical.
- ****Clique-degree pruning:**** a vertex with fewer than $k-1$ available neighbors cannot belong to a clique of size $k$.

The continuation engine was independently tested in both symmetry modes. Both maximum-size counts agree with the original search, and all 35 additional printed witness records passed the separate checker.

## **4. Repository delivery**

**[**Updated draft pull request #1**](https://github.com/iwasborninbali/oeis-A______-no-five-on-a-sphere/pull/1)**

Independent recount — N5 completeVerified files

The same branch and pull request contain all 50 delivery files, including the complete `parts.tsv`, updated `REPORT.md`, programs, raw logs and manifest.

****Integrity verification: 49 of 49 manifest entries passed SHA-256 verification after being read back from the final GitHub commit.**** The manifest itself also matched.

Final commit:

`2b2a04e4f09e0ba887e8b26755aa06c163920e24`

SHA-256 of `MANIFEST.sha256`:

`e34ca1b2ca635dd142c0ea1830a860a067aa17c1752de91e5b40160ad6b4cedd`

No changes were made to `main`. The PR remains a draft.

## **5. Final checkpoint**

The final audit is reproducible from the result directory:

```
sha256sum -c MANIFEST.sha256
python checkpoint.py summary
python checkpoint.py pending
```

Recorded audit output:

```
{'EXHAUSTED': 1953}
completed nodes 464020460
solutions 0
```

The pending command produces no output.

The computation establishes that the non-planar maximum for G₅ lies between 15 and 17 inclusive. Sizes 16 and 17 were not investigated. The computation itself finished within the requested budget, although repository transfer and integrity verification extended the reply time.

****Final verdict: COMPLETE independent recount.****

- Exhausted parts: ****1,953****
- Remaining parts: ****0****
- Commands for remaining computation: none.
