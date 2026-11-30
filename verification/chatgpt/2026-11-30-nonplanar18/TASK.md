# Task: an independent exhaustive search — no 18 points outside a plane in the 5 x 5 x 5 grid with no five on a sphere

For the Athanor lab (rules: `RULES.md` of `iwasborninbali/athanor-oeis`, section 4a: an independent recount). You
compute in your own container and write your own program from the definition below. Answer in English.

**Independence is the whole value of this task.** Another program for the same question exists in the lab's
repositories. Do not open any other file of this repository or of the lab's other repositories, and do not search
the web or the literature for this problem. Read only this file.

## Definitions

G_n is the grid {0, ..., n-1}^3. A set S of points of G_n is **admissible** if no five points of S lie on a common
sphere; a sphere has positive finite radius, a plane is not a sphere. S is **non-planar** if it is not contained in
one plane.

Facts you may use after checking them yourself:

1. Four points on a common circle together with any point outside the plane of the circle lie on a common sphere.
   Hence a non-planar admissible set has no four points on a common circle.
2. Four points that are not coplanar lie on exactly one sphere. Four coplanar points lie on a sphere exactly when
   they are on a common circle.
3. Every subset of an admissible set is admissible, and every non-planar set of at least t >= 4 points has a
   non-planar subset of exactly t points.
4. The trap: the 5 x 5 determinant with rows (x^2 + y^2 + z^2, x, y, z, 1) vanishes when five points are on a
   common sphere **or on a common plane**. Do not use it alone.

Use exact integer arithmetic only.

## The claim to check

**(N5) There is no non-planar admissible set of 18 points in G_5.**

Controls with the same program, to be reported with the same care:

- (N3) the largest non-planar admissible set in G_3 has 8 points;
- (N4) the largest non-planar admissible set in G_4 has 11 points.

These are our values. Report every disagreement plainly; a disagreement is a result, not a failure. If you find a
non-planar admissible set of 18 points in G_5, give its coordinates.

## Requirements

1. An exhaustive search. Every pruning rule and every symmetry reduction you use must be stated in the report with
   a short proof that it cannot lose a solution. Prefer rules that are easy to prove over rules that are fast.
2. Split the search into independent parts (for example by the first one or two chosen points) and print one line
   per finished part, `PART <id> EXHAUSTED nodes=<count>`, or `PART <id> FOUND <points>`. A part that was
   interrupted is not exhausted and must be run again whole. The report lists all parts and says why they cover
   everything.
3. Controls that the program finds what exists: non-planar admissible sets of 8 points in G_3, of 11 in G_4 and of
   15 in G_5 exist; find one of each with your program (do not ask us for them).
4. A self-check of the symmetry reduction: for G_3 and G_4, count all non-planar admissible sets of the maximum
   size twice, once with your symmetry reduction switched off, once with it on and multiplying each solution by
   the size of its orbit under the 48 symmetries of the cube. The two totals must agree; report them.
5. A separate small checker, sharing no code with the search, that tests a given set from the definition (every
   five points; planarity); run it on every set you report.

## How to work

- Another search of this question took about a quarter of an hour of one core. Yours may be slower: each reply
  should fit in about 15 to 20 minutes of your time. Save the list of finished parts to a file; at the end of each
  reply say what is finished and what remains. When we write "continue", go on from there.
- Record the machine (cores, memory), the compiler, the exact commands and the run times.

## What to return

- In the reply: a short REPORT (the definition as implemented, the method, the proof of each pruning rule, the table
  of parts, the controls, the self-check, what is not covered).
- Files: push through the GitHub connector to a **new branch** `chatgpt/2026-11-30-nonplanar18` of
  `iwasborninbali/oeis-A______-no-five-on-a-sphere`, into `verification/chatgpt/2026-11-30-nonplanar18/result/`:
  programs, logs, the list of parts, `REPORT.md`, and `MANIFEST.sha256` of every file; then open a draft pull
  request into `main`. Never push to `main`. No workflow files, no third-party code or data. After pushing, read
  the files back and compare hashes. If the connector cannot reach the repository, attach one archive with the
  same contents and give its SHA-256.
- Do not post or write to anyone.
