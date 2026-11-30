# Prior art: points of the cubic grid with no five on a sphere

Search of 30 November 2026 by the lab's rules (`LITERATURE-SEARCH.md`): a blind pass by a ChatGPT agent
(`prior-art/2026-11-30-chatgpt/`: the brief, the report verbatim and unverified, the identifiers as their
registries give them) and the guide's own pass over the open indexes (`prior-art/2026-11-30-guide/`: 40 queries).
The idea came from Aleksei Kudriashov on 30 Nov 2026 without knowledge of what follows.

## The problem is known, in two variants

- **C(n): no five points of [n]^3 on a sphere or on a plane** (a plane counts as a degenerate sphere). This is the
  variant in the literature under the name "no 5 on a sphere".
- **A(n): no five points on a sphere, planes allowed.** This is the reading we started from.

## Read by the guide (30 Nov 2026, from the arXiv full texts)

- A. Suk and E. P. White, *A note on the no-(d+2)-on-a-sphere problem*, arXiv:2412.02866 (first version 3 Dec
  2024; SoCG 2025). Introduction: the planar problem is Erdős and Purdy's (1981), "no four on a circle", a line
  counting as a degenerate circle; Thiele (1995) gave about n/4 points and the upper bound 5n/2 - 3/2; in [n]^d,
  "no d + 2 points on a sphere or a hyperplane" has the upper bound (d + 1) n and Thiele's lower bound
  Omega(n^(1/(d-1))), improved in this paper to n^(3/(d+1) - o(1)). Concluding remarks, on **our variant**:
  "Another natural question is to determine the maximum number of points that can be selected from [n]^d with no
  d + 2 points on a sphere, but allowing many points on a hyperplane", with the upper bound d(d+1) n^2 and a lower
  bound n^(2 - 4/(d+1) - o(1)). So A(n) is posed there, with bounds for d = 3: between n^(1 - o(1)) and 12 n^2.
- F. Charton, J. Ellenberg, A. Z. Wagner and G. Williamson, *PatternBoost*, arXiv:2411.00566 (1 Nov 2024), section
  4.2, "The 'no 5 on a sphere' problem": "How many points can we choose from an n x n x n grid, such that no 5
  points lie on a sphere? Here we treat planes as degenerate spheres"; Appendix B gives point sets.
- B. Georgiev, J. Gómez-Serrano, T. Tao and A. Z. Wagner, *Mathematical exploration and discovery at scale*,
  arXiv:2511.02864 (3 Nov 2025), section 40, Problem 6.60: "the size of the largest subset of [n]^3 such that no 5
  points lie on a sphere or a plane"; c n <= C(n) <= 4n (1995), the lower bound improved to n^(3/4 - o(1)).
- OEIS A395821 (live, Azmi C. Özgen, 14 Sep 2026): "Maximum number of points that can be chosen from an n X n
  grid so that no four of them lie on a common circle or on a common line": 1, 3, 5, 7, 9, 11, 14, 15, 18, 19.
  The planar entry follows the variant in which the degenerate case counts.
- OEIS, searched live by terms and words: the numbers 8, 11, 14, 18, 21, 23, 26, 28 give no entry; no entry
  found with "sphere" for this problem. Pending drafts were not examined.

## Reported by the agent, identifiers resolved, not read by the guide

- Lower bounds for C(n): PatternBoost 8, 11, 14, 18, 20, 22, 25, 27 for n = 3..10; AlphaEvolve 21, 23, 26, 28 for
  n = 7..10 and 31, 33 for n = 11, 12; community records up to n = 40 in 2026 (a GitHub issue of the AlphaEvolve
  problems repository, the pages of Cairn Commons claim C-42, Demonstrandum, and an audit by Carlos Toledo: the
  pages exist under the stated titles).
- Optimality for C(n): reported for n = 3 (8) and n = 4 (11) with SAT proofs, and for n = 5 (14) and n = 6 (18) by
  one exhaustive search without an independent check; the original source did not open for the agent (HTTP 410).
- Z. Dong and Z. Xu, *Large grid subsets without many cospherical points*, arXiv:2506.18113; A. Ghosal, R. Goenka
  and P. Keevash, *On subsets of lattice cubes avoiding affine and spherical degeneracies*, arXiv:2509.06935
  (Discrete Comput. Geom. 2026); T. Thiele's papers of 1995; Brass, Moser and Pach, Chapter 10, Problem 4.
- For A(n) the agent found no exact value beyond a(1) = 1 and a(2) = 4.

## Sentinels (kept from the agent; `prior-art/SENTINELS.md`)

Found by the agent: A280537, Thiele, Suk and White, Ghosal, Goenka and Keevash. Not found: A395821 (the agent
cannot open oeis.org and met only an indexed trace of it); the guide read the live entry.

## Verdict, as of 30 November 2026

- The problem: **known**, in both variants. Whatever we publish names Erdős and Purdy, Thiele, Suk and White,
  PatternBoost and the AlphaEvolve paper.
- Exact values of A(n) beyond n = 2 (this repository's a(3) = 9, a(4) = 12, a(5) = 17): `not-found` in the
  sources and queries listed. The search is to be repeated before any submission (`LITERATURE-SEARCH.md`,
  section 9), with the terms 1, 4, 9, 12, 17 as fingerprints and with the OEIS drafts.
- Exact values of C(n): `partly-known` by report (n = 3, 4 with proofs; n = 5, 6 without an independent check);
  not in the OEIS by our searches.

## Limits

Google Scholar, Semantic Scholar and MathSciNet were not reached. The community pages and Thiele's papers were not
read by the guide. OEIS drafts were not examined. The agent could not open oeis.org.
