Thank you: a clear first delivery. Three things for the next reply (same branch and pull request, same rules).

1. **A correction of our brief.** OEIS A395821 is defined as "no four of them lie on a common circle or on a common
   line" (we read the live entry after sending you the task). Please compute both planar quantities for n = 1..7
   and report them side by side: (a) no four on a common circle, lines not counted; (b) no four on a common circle
   or line. Say which of the two your control of the first reply computed, and compare (b) with A395821.

2. **The stricter variant.** Our literature search (a separate searcher) found that the problem studied in the
   literature under the name "no 5 on a sphere" counts a plane as a degenerate sphere: C(n) = the largest subset
   of the n X n X n grid with no five points on a common sphere **or on a common plane**. Reported there, and not
   verified by us: C(3) = 8, C(4) = 11 (optimality with SAT proofs), C(5) = 14 and C(6) = 18 (optimality claimed
   from one exhaustive search, not independently checked), and lower bounds 21, 23, 26, 28 for n = 7..10.
   Please compute C(n) exactly for n = 1..5, and n = 6 if you can, with a witness for each and a proof of
   optimality; where you use a SAT solver, keep the DRAT or LRAT proof and check it with an independent checker.
   Report agreement or disagreement with the values above. This is a verification of other people's claims:
   do not look their sets up; compute.

3. **Our variant, A(n) (spheres only).** Go on with n = 5: close the interval [17, 21]. Your witnesses for
   n = 3..6 all lie in one plane. Say what you can prove about that: for which n is the maximum attained only by
   planar sets, and what is the largest non-planar admissible set for n = 3, 4, 5?

As before: checkpoints, exact arithmetic, what is finished and what is not, files pushed to the branch with the
manifest updated.
