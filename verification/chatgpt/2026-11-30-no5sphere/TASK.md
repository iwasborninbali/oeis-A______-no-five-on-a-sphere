# Task: first terms of a new sequence — points of the cubic grid with no five on a sphere

For the Athanor lab (rules: `RULES.md` of this repository, section 4a). The idea is Aleksei Kudriashov's (30 Nov
2026): the ladder "two points fix a line, three a plane, four a sphere"; no three in line and no four coplanar
are known problems on grids, this is the next step. You compute in your own container; write your own programs
from the definition below. Answer in English.

## Definition

For n >= 1, a(n) is the largest size of a set S of points of the grid {0, ..., n-1}^3 such that **no five points
of S lie on a common sphere**. A sphere is a sphere of positive finite radius in R^3. A plane is not a sphere.

Consequences you must respect (check them yourself before relying on them):

1. Five points with three of them collinear are never on a common sphere.
2. Five coplanar points are on a common sphere exactly when they are on a common circle.
3. Four points on a common circle together with any fifth point outside their plane are on a common sphere (the
   spheres through a circle sweep out all of space outside its plane).
4. **The trap:** the 5 X 5 determinant with rows (x^2 + y^2 + z^2, x, y, z, 1) vanishes when the five points are
   on a common sphere **or on a common plane**. Do not use it alone: treat coplanar five-point sets separately.
5. a(1) = 1 and a(2) = 4 (all eight points of the 2 X 2 X 2 grid are on one sphere, so any five are).

Use exact integer arithmetic only.

## What to compute

1. a(n) exactly for n = 1, 2, 3, 4, and further as far as you can **prove**. For each n: the value; one witness
   set (coordinates); and the proof that no larger set exists (an exhaustive search with a stated symmetry
   reduction, or a SAT or integer-programming run whose optimality is certified; say exactly which).
2. Where an exact value is out of reach: the best lower bound with a witness, and the best upper bound you can
   prove, with its argument.
3. If cheap: the number of maximum sets, in all and up to the 48 symmetries of the cube.
4. **A control against a published sequence:** with the same code for "on a common circle", compute the largest
   number of points of the n X n grid with no four on a common circle for n = 1..7 and compare with OEIS A395821
   (1, 3, 5, 7, 9, 11, 14). Report every disagreement.
5. **A control of your own:** for n = 3, a second computation that shares no code with the first (a plain brute
   force over subsets, or a different formulation).

## How to work

- Each reply should fit in about 15 to 20 minutes of your time. Save checkpoints to files; say at the end of each
  reply what is finished, what is running, and what comes next. When we write "continue", go on from there.
- Record the machine (cores, memory), the commands and the run times.

## What to return

- In the reply: a short REPORT (definition as you implemented it, the table n, a(n), status exact or bounds,
  witnesses, the method of each proof, the two controls, what is not covered).
- Files: push through the GitHub connector to a **new branch** `chatgpt/2026-11-30-no5sphere` of
  `iwasborninbali/athanor-oeis`, into `tasks/2026-11-30-no-five-cospherical/result/`: programs, logs, witnesses,
  `REPORT.md`, and `MANIFEST.sha256` of every file; then open a draft pull request into `main`. Never push to
  `main`. No workflow files, no third-party code or data. After pushing, read the files back and compare hashes.
  If the connector cannot reach the repository, attach one archive with the same contents and give its SHA-256.
- Do not search the literature for this task: another searcher does that, and we want your numbers computed, not
  looked up. Do not post or write to anyone.
