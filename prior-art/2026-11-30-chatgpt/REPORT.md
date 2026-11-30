# Report of a ChatGPT agent (thread prior-art-no5sphere, 30 Nov 2026): UNVERIFIED

Kept verbatim (LITERATURE-SEARCH.md 5.7). What the guide resolved and read is in `../../PRIOR-ART.md`.

---

I’ll separate the finite-radius sphere problem from the sphere-or-hyperplane variant, then search sequence databases, mathematical papers, and informal sources in both vocabularies. I’ll track what I can actually open and verify, including gaps in citation chasing.

The literature already contains an asymptotic construction of size $n-o(n)$ for the stricter sphere-or-hyperplane problem, and several 2026 computational projects report small-grid results for that variant. I’m now checking the sphere-only formulation separately, because those numerical records cannot automatically be treated as exact values for your sequence.

I found a 2017 forum discussion that distinguishes genuine circles from degenerate circles, and a 2025 conference paper that explicitly discusses allowing many points on a hyperplane. Those are especially relevant to your definition. The OEIS’s direct search pages are currently inaccessible to me, so I can check indexed records but cannot yet clear pending drafts or give a definitive OEIS absence result.

Verified geometric claims

Clarified the evidence

# **Independent prior-art search: cubic grids with no five cospherical points**

Athanor · Literature-search report · 29 November 2026

****Verdict****

partly-known

****The mathematical problem has already been posed explicitly in the literature. However, I did not find a published sequence of exact maxima for the finite-radius, sphere-only formulation.****

| Question | Result |
| --- | --- |
| Originality of the problem | Previously posed |
| Published exact sphere-only values | Not found beyond trivial cases |
| Existing identical OEIS entry | Not found; database access incomplete |
| Published theoretical bounds | Found |
| Computational results for a stricter variant | Extensive, through $n=40$ |
| Active independent research | Confirmed |

The most important discovery is a paper by ****Andrew Suk and Ethan Patrick White****, first circulated in December 2024 and published at SoCG 2025. Its concluding remarks explicitly distinguish the problem in your claim sheet from the more commonly studied problem in which hyperplanes are regarded as degenerate spheres.

A second important discovery is that numerous AI-assisted research projects have computed configurations for the stricter problem during 2024–2026. Some have reported exhaustive optimality proofs for small grids. These results must not be mistaken for exact solutions of your problem.

The search supports proceeding with the sphere-only computation, subject to a further OEIS clearance once additional exact terms are available.

## **Vocabulary**

### **Primary mathematical terminology**

| Concept | Names and search variants |
| --- | --- |
| Three-dimensional problem | No-five-on-a-sphere problem; no-5-on-a-sphere; no five cospherical points |
| General dimension | No-$(d+2)$-on-a-sphere problem |
| Planar predecessor | No-four-on-circle problem; no-four-on-a-circle problem |
| Geometric degeneracy | Cospherical, co-spherical, cospheral, concyclic, cocircular, co-circular |
| Ambient object | Lattice cube, integer grid, cubic grid, Cartesian grid, lattice points |
| Definition variants | Generalized sphere, degenerate sphere, sphere or hyperplane, sphere-only |
| Related extremal problems | No-three-in-line, no-four-coplanar, general position, affine degeneracies, spherical degeneracies |
| Related configurations | Cyclic quadrilaterals, isosceles trapezia, isosceles trapezoids |
| Algebraic constructions | Modular moment curve, modular parabola, finite-field rational curve |

### **Vocabulary in neighbouring fields**

The mathematical connections include paraboloid lifting, affine independence after lifting, Delaunay degeneracies, empty-sphere predicates, finite-field arcs, subspace-evasive sets, hypergraph independent sets, SAT-based extremal search and integer determinant certificates.

Not all these neighbouring vocabularies received equally extensive searches.

### **Multilingual vocabulary**

| Language | Search terminology |
| --- | --- |
| German | Gitterpunkte, Kugel, fünf Punkte, Thiele |
| French | Cinq points sur une sphère, réseau, grille |
| Russian | Пять точек на сфере, решётка, комбинаторная геометрия |

### **Normalization of definitions**

Throughout this report I distinguish three extremal functions:

- $A_d(n)$: no $d+2$ points on a genuine finite-radius sphere. This is the claim-sheet definition.
- $C_d(n)$: no $d+2$ points on either a sphere or a hyperplane. This is the standard generalized-sphere formulation.
- $B_d(n)$: no $d+2$ cospherical points and no $d+1$ points on a hyperplane.

In particular,

$$
B_d(n)\le C_d(n)\le A_d(n),
\qquad a(n)=A_3(n).
$$

These are maximum cardinalities, not counts of configurations, not counts up to symmetry, and not merely maximal configurations.

The grids $\{0,\ldots,n-1\}^d$ and $\{1,\ldots,n\}^d$ are equivalent by translation. The grid $\{0,\ldots,n\}^d$, by contrast, changes the argument to $n+1$.

## **Search log**

The search interfaces did not expose reliable total hit counts. Accordingly, `NR` means that the total number of returned records was not reported, and counts prefixed by ≥ are conservative lower counts of relevant records examined, not invented database totals.

Multiple closely related queries are grouped in some rows. This is a reconstructed substantive search log, not a complete machine-exported record of every retrieval request.

| # | Source | Exact query as run / retrieval request | Records returned | Records looked at | Relevant found |
| --- | --- | --- | --- | --- | --- |
| L01 | General web index | `grid lattice points "no five" sphere problem` | NR | ≥5 | F4, F8–F13 |
| L02 | General web index | `"no five" "sphere" lattice grid points Erdős` | NR | ≥3 | F1–F4 |
| L03 | General web index | `lattice grid no d+2 cospherical points finite field paraboloid no four concyclic problem` | NR | ≥3 | F4–F6 |
| L04 | General web index | `grid points no five cospherical cubic grid combinatorial geometry` | NR | ≥3 | F4–F6 |
| L05 | OEIS indexed pages | `site:oeis.org "no five" "sphere" grid` | NR | Indexed results | No identical entry located |
| L06 | OEIS indexed pages | `site:oeis.org "cospherical" grid` | NR | Indexed results | No identical entry located |
| L07 | OEIS indexed pages | `site:oeis.org "no four" "circle" grid`; `site:oeis.org "concyclic" "maximum" grid`; `site:oeis.org "no four" "concyclic" grid` | NR | ≥2 | F15 |
| L08 | OEIS native numerical search | `https://oeis.org/search?q=1%2C4` | Access failed | 0 | Indeterminate |
| L09 | OEIS shifted/difference searches | `https://oeis.org/search?q=0%2C1%2C4`; `https://oeis.org/search?q=0%2C3` | Access failed | 0 | Indeterminate |
| L10 | OEIS neighbouring entries | `site:oeis.org/A280537 "coplanar"`; `site:oeis.org/A399138 "collinear"` | NR | 4 indexed records | F15 |
| L11 | OEIS historical leads | `site:oeis.org A395821`; `site:oeis.org/A395623` | NR | Indexed records | Unresolved historical lead |
| L12 | OEIS numerical relative | `site:oeis.org "1, 3, 5, 7, 9, 11" "circle"` | NR | Indexed results | No confirmed match |
| L13 | zbMATH Open | `site:zbmath.org "cospherical" grid`; `site:zbmath.org "no-four-on-circle" Thiele` | NR | Indexed results | No additional verified work |
| L14 | zbMATH native | `https://zbmath.org/?q=ti%3A%22no-four-on-circle%22` | Access failed | 0 | Indeterminate |
| L15 | arXiv, all years | `site:arxiv.org (cospherical OR "spherical degeneracies" OR "no-four-on-a-circle") (grid OR lattice)` | NR | ≥5 | F4–F8 |
| L16 | arXiv, last 730 days | `site:arxiv.org (cospherical OR "no 5 on a sphere" OR "no-four-on-a-circle") (grid OR lattice)` | NR | ≥5 | F4–F7, F9 |
| L17 | Google Scholar | `site:scholar.google.com "no-four-on-circle" Thiele`; `https://scholar.google.com/scholar?q=%22no-four-on-circle%22` | Native access failed | Indexed results only | F2 lead |
| L18 | Semantic Scholar | `site:semanticscholar.org "Large grid subsets without many cospherical points"` | NR | Indexed results | No additional primary result |
| L19 | OpenAlex | `site:openalex.org "no-(d+2)-on-a-sphere"` | NR | Indexed results | No additional primary result |
| L20 | OpenAlex API | `https://api.openalex.org/works?search=Large%20grid%20subsets%20without%20many%20cospherical%20points` | Access failed | 0 | Indeterminate |
| L21 | Crossref | `site:crossref.org "no-four-on-circle" Thiele` | NR | Indexed results | F2 bibliographic lead |
| L22 | Backward citation chasing | `Thiele "no-four-on-circle" thesis sphere lattice`; `"Geometric Selection Problems and Hypergraphs" Thiele dissertation pdf` | NR | ≥3 | F2 |
| L23 | Historical problem attribution | `"no-four-on-circle" Thiele "Erdős" Purdy 1981`; `"Lattice points, no four on a circle" "Purdy" Guy` | NR | ≥3 | F1 |
| L24 | Problem collections | `"Research Problems in Discrete Geometry" "sphere" "lattice" Brass Moser Pach` | NR | 1 full-text book extract | F3 |
| L25 | Forward citation chasing | `"A Note on the No" "On-a-Sphere" Suk White cited`; `"Large grid subsets without many cospherical points" Xu cited` | NR | ≥5 | F5–F7, recent talks |
| L26 | Reference lists and introductions | Suk–White; Dong–Xu; Ghosal–Goenka–Keevash; July 2026 and September 2026 papers | ≥5 papers | ≥5 full texts | F1–F7 |
| L27 | Citations by OEIS number | `"A399894" -site:oeis.org`; `"A395821" -site:oeis.org`; `"A280537" "sphere" -site:oeis.org` | NR | Indexed results | No direct sphere-only result |
| L28 | MathOverflow | `site:mathoverflow.net ("no four on a circle" OR "no five on a sphere" OR cospherical) grid` | NR | ≥1 | F14 |
| L29 | Mathematics Stack Exchange | Circle-only and generalized-circle grid queries | NR | ≥1 full discussion | F14 |
| L30 | SeqFan | `site:list.seqfan.eu ("circle" OR "sphere") "grid" "no four"` | NR | Indexed results | None confirmed |
| L31 | Wikipedia | `site:en.wikipedia.org "no-four-on-a-circle"` | NR | Indexed results | None additional |
| L32 | MathWorld | `site:mathworld.wolfram.com "no-four-on-a-circle"` | NR | Indexed results | None additional |
| L33 | Erdős Problems | `site:erdosproblems.com "no-four-on-a-circle" grid` | NR | Partial access | No matching numbered problem confirmed |
| L34 | GitHub | `site:github.com "no-five-on-a-sphere" "LRAT"`; `site:github.com "no five on a sphere" "sphere-only"` | NR | ≥2 | F10–F13 |
| L35 | GitHub computational projects | `site:github.com/hashkanna/mendel-evolve no5sphere` | NR | ≥2 | F11–F13 |
| L36 | Zenodo | `site:zenodo.org "no five" sphere grid`; `site:zenodo.org "no-five-sphere-grid-certificates"` | NR | Indexed results | Certificate lead; deposit not verified |
| L37 | Computational exactness | `"no five on a sphere" grid "exact" OR "SAT"` | NR | ≥3 | F8–F13 |
| L38 | PatternBoost | `"PatternBoost" "no five" sphere` | NR | ≥2 | F8–F9 |
| L39 | Plain numerical fingerprint | `"1, 4"` | NR | Unrelated results | None |
| L40 | German web index | `"fünf" "Kugel" Gitterpunkte Thiele` | NR | Indexed results | None additional |
| L41 | French web index | `"cinq points" "sphère" "réseau" grille combinatoire` | NR | Indexed results | None additional |
| L42 | Russian web index | `"пять точек" "сфере" решетка комбинаторная геометрия` | NR | Indexed results | None additional |
| L43 | AI-result collections | AlphaEvolve Problem 6.60; Demonstrandum; Cairn Commons C-42; Numaro; FrontierShift | ≥5 pages | ≥5 | F9–F13 |
| L44 | Independent certificate audit | Carlos Toledo, **The AlphaEvolve repository's community certificates, decided** | 1 | 1 full text | F13 |

The available fingerprint $1,4$ has very low discriminatory power. Its difference sequence contains only the number $3$. A middle run cannot meaningfully be searched until additional terms exist.

## **Findings**

## **I. Historical origins and theoretical literature**

### **F1 — Erdős and Purdy: the planar predecessor**

****Bibliographic record:**** Paul Erdős and George Purdy, no-four-on-a-circle problem, recorded in Richard K. Guy, **Unsolved Problems in Number Theory**, Problem F3. First edition, Springer, 1981; later editions include the third edition of 2004.

****First public date:**** Known by 1981; original posing date not independently established.

****Status:**** `known from a citation`

****Found through:**** L23, L26.

****Location:**** Guy, Problem F3, as identified in the introduction of the later Ghosal–Goenka–Keevash paper.

The later paper explicitly attributes the problem to Erdős and Purdy and includes straight lines as degenerate circles. It also reports an early lower bound of order

$$
n^{2/3-o(1)}.
$$

![](https://www.google.com/s2/favicons?domain=https://link.springer.com&sz=32)Springer Nature Link

****Relation to the claim:**** Related only. This is the historical two-dimensional predecessor of the generalized-sphere problem.

The attribution of the entire cubic-grid sphere-only problem directly to Erdős should therefore be treated with caution. The historical chain supports an attribution of the planar generalized problem to Erdős and Purdy, not necessarily every subsequent variant.

### **F2 — Thorsten Thiele, 1995**

****Bibliographic records:****

Thorsten Thiele, “The no-four-on-circle problem,” **Journal of Combinatorial Theory, Series A**, 71(2), 332–334, 1995.

Thorsten Thiele, **Geometric Selection Problems and Hypergraphs**, doctoral dissertation, Freie Universität Berlin, 1995.

****First public date:**** 1995.

****Status:**** `known from a citation`; original journal full text and dissertation `not opened`.

****Found through:**** L13, L17, L21–L23, L26.

Later papers credit Thiele with the planar bounds

$$
\frac n4<C_2(n)\le \frac{5n-3}{2},
$$

and with posing the higher-dimensional generalized-sphere problem and establishing

$$
C_d(n)=\Omega_d\left(n^{1/(d-1)}\right).
$$

The planar construction uses a restricted modular parabola, and the higher-dimensional construction uses a restricted modular moment curve. ![](https://www.google.com/s2/favicons?domain=https://link.springer.com&sz=32)Springer Nature Link+1

****Relation to the claim:**** Weaker bounds implied for the sphere-only problem; historical priority for the standard higher-dimensional relative.

For the cubic grid, Thiele's construction gives

$$
A_3(n)\ge C_3(n)=\Omega(\sqrt n).
$$

This lower bound has since been superseded.

### **F3 — Brass, Moser and Pach, 2005**

****Bibliographic record:**** Peter Brass, William Moser and János Pach, **Research Problems in Discrete Geometry**, Springer, 2005.

****First public date:**** 2005.

****Location:**** Section 10.1, Problem 4, p. 418.

****Quotation:****

> no $d+2$ points on a sphere or a hyperplane?

****Status:**** `read in full text` — relevant problem statement in the digitized book text.

****Found through:**** L24, L26.

[Digitized book, relevant problem statement](https://nzdr.ru/data/media/biblio/kolxoz/M/MD/Brass%20P.%2C%20Moser%20W.%2C%20Pach%20J.%20Research%20problems%20in%20discrete%20geometry%20%28Springer%2C%202005%29%28ISBN%200387238158%29%28O%29%28513s%29_MD_.pdf) ![](https://www.google.com/s2/favicons?domain=https://nzdr.ru&sz=32)nzdr.ru

****Relation to the claim:**** Related only, but directly relevant to the stricter variant.

Problem 3 immediately preceding it concerns avoiding $d+1$ points on a hyperplane. These are separate extremal problems in the book.

I retrieved the textual problem statement; attempts to render the corresponding scanned pages failed.

### **F4 — Suk and White: explicit prior posing of the exact claim-sheet object**

Direct prior art

****Bibliographic record:**** Andrew Suk and Ethan Patrick White, “A Note on the No-$(d+2)$-On-a-Sphere Problem,” **41st International Symposium on Computational Geometry (SoCG 2025)**, LIPIcs 332, article 76, pp. 76:1–76:8.

****Identifiers:****

- [arXiv:2412.02866](https://arxiv.org/abs/2412.02866)
- [DOI: 10.4230/LIPIcs.SoCG.2025.76](https://doi.org/10.4230/LIPIcs.SoCG.2025.76)
- [Publisher's full text](https://drops.dagstuhl.de/storage/00lipics/lipics-vol332-socg2025/html/LIPIcs.SoCG.2025.76/LIPIcs.SoCG.2025.76.html)

****First public date:**** 3 December 2024, preprint; conference publication 2025.

****Location:**** Section 4, concluding remarks, final two paragraphs before the references.

****Quotation:****

> with no $d+2$ points on a sphere, but allowing many points on a hyperplane.

****Status:**** `read in full text`

****Found through:**** L01–L04, L15–L16, L25–L26.

****Relation to the claim:**** Same object and same extremal question. Partial theoretical results, not an exact numerical sequence.

This is the decisive reference. The authors give the sphere-only upper bound

$$
\boxed{A_d(n)\le d(d+1)n^2}
$$

and the lower bound

$$
\boxed{A_d(n)\ge
n^{2-4/(d+1)-o(1)}}.
$$

For $d=3$, these specialize to an upper bound of $12n^2$ and a lower bound with exponent $1-o(1)$. ![](https://www.google.com/s2/favicons?domain=https://drops.dagstuhl.de&sz=32)drops.dagstuhl.de+1

The construction for the sphere-only lower bound is particularly relevant: it takes points from a two-dimensional grid embedded in the higher-dimensional cube. A sphere intersects that plane in a circle, a singleton, or the empty set. It then uses a lattice-point bound for circles and probabilistic deletion.

The main part of the same paper concerns $C_d(n)$, establishing

$$
C_d(n)\ge n^{3/(d+1)-o(1)}.
$$

The paper also uses a modular moment-curve construction to establish a related result: a linear-sized grid subset containing neither $d+1$ coplanar points nor $2d$ cospherical points.

****Priority implication:**** A future Athanor note should cite Suk and White as explicitly posing the finite-radius-only problem. It should not describe that problem itself as newly introduced.

### **F5 — Dong and Xu: linear-sized generalized-sphere configurations**

****Bibliographic record:**** Zichao Dong and Zijian Xu, “Large grid subsets without many cospherical points,” 2025.

****Identifier:**** [arXiv:2506.18113](https://arxiv.org/html/2506.18113).

****First public date:**** 22 June 2025.

****Location:**** Theorems 2 and 3; proofs in the final part of the paper.

****Quotation from Theorem 2:****

$$
C_d(n)\ge n-o(n).
$$

Here I have normalized the authors' extremal-function notation to the notation of this report.

****Status:**** `read in full text`

****Found through:**** L03–L04, L15–L16, L18–L20, L25–L26.

****Relation to the claim:**** A stronger avoidance condition, yielding a lower bound for the claim-sheet object.

The authors establish, for every fixed $d\ge2$,

$$
n-o(n)\le C_d(n)\le(d+1)n.
$$

Thus the order of growth of the generalized-sphere problem is settled:

$$
\boxed{C_d(n)=\Theta_d(n).}
$$

They also establish

$$
B_d(n)\ge \frac{1-o(1)}{d+1}n.
$$

![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org

****Construction:**** A rational parametric curve over a finite field $\mathbb F_p$, with $p\equiv1\pmod4$. Substituting its coordinate functions into the equations of spheres and hyperplanes reduces intersections to polynomial root bounds. The construction provides at least $p-d-2$ distinct points, after which translation and prime-distribution results transfer the construction to the integer grid.

This is the strongest general linear-order result I found for $C_d(n)$.

It does ****not**** establish $A_d(n)=\Theta(n)$.

### **F6 — Ghosal, Goenka and Keevash: counting cyclic and spherical configurations**

****Bibliographic record:**** Anubhab Ghosal, Ritesh Goenka and Peter Keevash, “On Subsets of Lattice Cubes Avoiding Affine and Spherical Degeneracies,” **Discrete & Computational Geometry**, 2026.

****Identifiers:****

- [arXiv:2509.06935](https://arxiv.org/abs/2509.06935)
- [DOI: 10.1007/s00454-026-00853-7](https://link.springer.com/article/10.1007/s00454-026-00853-7)

****First public date:**** 8 September 2025; journal publication 2026.

****Locations:**** Theorems 1.3 and 1.5; Corollaries 1.4 and 1.6; Appendix A.

****Quotation, Theorem 1.3:****

> The number of cyclic quadrilaterals with vertices in $[n]^2$ is $\Theta(n^5)$.

****Status:**** `read in full text`

****Found through:**** L03–L04, L15–L16, L25–L26.

****Relation to the claim:**** Related counting theorems with consequences for lower-bound constructions.

The planar theorem improves knowledge of the forbidden configurations themselves. The authors also give an alternative randomized construction with

$$
C_2(n)\ge\frac{7n}{12}
$$

for sufficiently large $n$.

Their higher-dimensional spherical-configuration count, writing $S(n,d)$ for their count of forbidden tuples, satisfies bounds of the form

$$
\begin{aligned}
n^{d^2+d-2}\lesssim_d S(n,d)
\lesssim_d{}&
n^{d^2+2d-4+c/\log\log n}\\
&+n^{d^2+d}\log n.
\end{aligned}
$$

![](https://www.google.com/s2/favicons?domain=https://link.springer.com&sz=32)Springer Nature Link

The resulting generalized-sphere lower bounds improve some earlier exponents in dimensions $d\ge4$, but are superseded in order of growth by Dong and Xu.

****Important for Athanor:**** The cyclic-quadrilateral counting theorem combines with F4 to give a stronger lower bound for your sphere-only problem by a short argument. I give this deduction separately below rather than attributing it to the authors.

### **F7 — Recent planar advances, 2026**

#### **F7a. A near-**$2n$ **lower bound**

****Bibliographic record:**** Anubhab Ghosal, Ritesh Goenka, Alexandr Grebennikov, Peter Keevash, Matthew Kwan and Huy Tuan Pham, “No-$(k+1)$-in-line problem for $k\ge3$,” 2026.

****Identifier:**** [arXiv:2607.05255](https://arxiv.org/html/2607.05255).

****First public date:**** 6 July 2026.

****Location:**** Section 1.2, Theorem 1.5; Section 6; Appendix B.

****Quotation, from the theorem statement:****

> does not contain four points on a circle or on a line.

****Status:**** `read in full text`

****Found through:**** L15–L16, L25–L26.

****Relation to the claim:**** Related planar extremal result, also yielding bounds for the circle-only variant.

The authors prove

$$
\boxed{C_2(n)\ge 2n-o(n).}
$$

Together with the established upper bound, this gives

$$
2n-o(n)\le C_2(n)\le\frac{5n-3}{2}.
$$

The proof uses probabilistic hypergraph matchings and the fact that almost all cyclic quadrilaterals in the grid are isosceles trapezia. The authors suggest that the constant $2$ may be improvable. ![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org

Appendix B contains the following ****computational lower bounds****, not an exact sequence, starting at $n=1$:

1, 3, 5, 7, 9, 11, 14, 15, 18, 19, 21, 23, 26, 27, 29, 31, 33, 35, 36, 38, 41, 42, 44, 45, 47, 49, 50, 52, 54, 55.

Generalized planar circles: $C_2(n)$, n = 1–30, reported achievable sizes.

The appendix also considers a weaker proxy problem excluding four collinear points and isosceles trapezia, rather than all cyclic quadruples. Its reported lower-bound terms begin

$$
1,3,5,7,10,13,15,17,20,22,24,27,\ldots
$$

The proxy must not be identified with either the circle-only or generalized-circle problem. ![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org

#### **F7b. Infinite extensible configurations**

****Bibliographic record:**** Anubhab Ghosal and Ritesh Goenka, “The extensible no-four-on-a-circle problem,” 2026.

****Identifier:**** [arXiv:2609.20447](https://arxiv.org/html/2609.20447).

****First public date:**** 17 September 2026.

****Location:**** Theorem 1.1.

****Statement:**** An infinite subset of the integer plane exists which avoids four points on a circle or line and has at least $cn$ points in every sufficiently large $n\times n$ initial grid, for some positive constant $c$.

****Status:**** `read in full text`

****Found through:**** L16, L25–L26.

****Relation to the claim:**** Related only; strong evidence of current research activity.

The proof uses weighted random sampling and deletion. It addresses extensibility of the configurations, rather than independent maximization for every $n$. ![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org

## **II. Exact computations and AI-assisted prior art**

All the cubic-grid computational results in this section concern $C_3(n)$, the sphere-or-plane version, unless explicitly indicated otherwise.

### **F8 — PatternBoost, November 2024**

****Bibliographic record:**** François Charton, Jordan Ellenberg, Adam Zsolt Wagner and Geordie Williamson, “PatternBoost: Constructions in Mathematics with a Little Help from AI.”

****Identifier:**** [arXiv:2411.00566](https://arxiv.org/html/2411.00566).

****First public date:**** 1 November 2024.

****Location:**** Section 4.2, “The ‘no 5 on a sphere’ problem”; Appendix B.

****Quotation:****

> Here we treat planes as degenerate spheres

****Status:**** `read in full text`

****Found through:**** L01, L15, L37–L38.

****Relation to the claim:**** Stronger avoidance condition; explicit constructions giving lower bounds for $a(n)$.

PatternBoost combines transformer-generated candidate configurations with local search.

Appendix B prints actual coordinates of the constructions.

| $n$ | Reported achievable size |
| --- | --- |
| 3 | 8 |
| 4 | 11 |
| 5 | 14 |
| 6 | 18 |
| 7 | 20 |
| 8 | 22 |
| 9 | 25 |
| 10 | 27 |

![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org+1

The paper also discusses experiments using SAT solvers and linear programming for small grids. I did not find an independently reproducible optimality certificate in the portions retrieved that would justify marking the above entire table as exact maxima.

### **F9 — AlphaEvolve, November 2025**

****Bibliographic record:**** Bogdan Georgiev, Javier Gómez-Serrano, Terence Tao and Adam Zsolt Wagner, “Mathematical exploration and discovery at scale,” 2025.

****Identifier:**** [arXiv:2511.02864](https://arxiv.org/html/2511.02864).

****First public date:**** 3 November 2025.

****Location:**** Section 40, Problem 6.60.

****Quotation:****

> such that no 5 points lie on a sphere or a plane.

****Status:**** `read in full text`

****Found through:**** L01, L16, L37–L38, L43.

****Relation to the claim:**** Stronger avoidance condition, improved computational lower bounds.

AlphaEvolve reports the following improvements:

| $n$ | PatternBoost | AlphaEvolve |
| --- | --- | --- |
| 7 | 20 | 21 |
| 8 | 22 | 23 |
| 9 | 25 | 26 |
| 10 | 27 | 28 |
| 11 | — | 31 |
| 12 | — | 33 |

![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arxiv.org

These are explicit lower bounds, not asserted optima.

The published definition leaves no ambiguity: the numerical results concern $C_3$, not $A_3$.

### **F10 — Small-grid optimality claims, September 2026**

****Bibliographic record:**** Ben Guo, “Small grids with no five points on a sphere,” associated with the `hraness/algal-lab` project, 2026.

****First public date:**** September 2026, according to the indexed record; exact day unverified.

****Identifier:**** Original article and repository files were not successfully retrieved. I therefore do not give them as verified primary-source identifiers.

****Location:**** Small-grid exact-search results, as reproduced in Cairn Commons claim C-42.

****Status:**** `known from a citation`; original work `not opened`.

****Found through:**** L34, L37, L43.

The secondary report states that the project obtained the following results for the sphere-or-plane problem:

| $n$ | Reported optimum | Reported upper-bound method |
| --- | --- | --- |
| 3 | 8 | SAT UNSAT proof for size 9, LRAT checking |
| 4 | 11 | SAT UNSAT proof for size 12, LRAT checking |
| 5 | 14 | Single-implementation exhaustive layer search |
| 6 | 18 | Single-implementation exhaustive layer search |

The independent Cairn report explicitly declines to regard the last two values as independently certified optima. It also states that its reviewers did not rerun the LRAT refutations for $n=3,4$. ![](https://www.google.com/s2/favicons?domain=https://cairn-commons.com&sz=32)Cairn Commons

****Relation to the claim:**** Related exact-search results for the stricter variant. Their upper-bound proofs do not transfer to the sphere-only problem.

The original article returned HTTP 410 Gone on retrieval. This finding therefore requires primary-source follow-up before it is cited as an established exact computation.

### **F11 — Community records beyond AlphaEvolve**

****Bibliographic records:**** Several independent online computational projects, 2026.

| Source | Reported result | First public date |
| --- | --- | --- |
| John Erlbacher / Demonstrandum | $C_3(13)\ge36$ | June 2026 |
| Numaro, report NUMARO-2026-009 | Lower bounds for $14\le n\le26$ | July 2026 |
| `milesandmistakes` | Improved small-grid configurations and certificates | August 2026 |
| `hashkanna/mendel-evolve` | Extensive improved configurations through $n=40$ | 2026 |
| `0thernet` | Additional improved configurations | 2026 |

****Opened resources:****

- [Demonstrandum: No 5 on a Sphere](https://demonstrandum-research.org/p/no-5-on-a-sphere/)
- [AlphaEvolve community issue #6](https://github.com/google-deepmind/alphaevolve_repository_of_problems/issues/6)

****Status:**** `read in full text` for the retrieved online reports and discussion; some individual certificate files are `known from a citation`.

****Found through:**** L34–L36, L43.

****Relation to the claim:**** Stronger avoidance condition; independently reported constructions.

The Demonstrandum construction for $n=13$ consists of 18 antipodal pairs, giving 36 points. Other projects used local search, evolutionary methods and symmetry-based searches.

![](https://www.google.com/s2/favicons?domain=https://demonstrandum-research.org&sz=32)Demonstrandum+2

These projects constitute particularly important prior art for computational methods and lower-bound witnesses.

### **F12 — Cairn Commons, claim C-42**

****Bibliographic record:**** `oren` and contributors, “Published certificates extend the AlphaEvolve table for the no-5-on-a-sphere problem,” Cairn Commons claim C-42.

****Identifier:**** [Cairn Commons C-42](https://cairn-commons.com/claims/C-42).

****First public date:**** November 2026; independent review dated 15 November 2026.

****Location:**** Claim evidence, certificate-source table, and review.

****Quotation:****

> no completeness of the search, no optimality for n ≥ 5, priority not adjudicated

****Status:**** `read in full text`

****Found through:**** L34–L35, L43.

****Relation to the claim:**** Stronger avoidance condition; extensive certified lower-bound data.

The report collects 38 point sets, for $n=3,\ldots,40$. It describes two exact-arithmetic validation methods and a further independent review. The certificate list records source commits and hashes.

The checking method uses the paraboloid lift

$$
(x,y,z)\longmapsto
(x,y,z,x^2+y^2+z^2)
$$

and detects five lifted points on a hyperplane.

![](https://www.google.com/s2/favicons?domain=https://cairn-commons.com&sz=32)Cairn Commons+1

I inspected the reported methods and results but did not independently execute the certificate checkers.

### **F13 — Independent audit by Carlos Toledo**

****Bibliographic record:**** Carlos Toledo, “The AlphaEvolve repository's community certificates, decided,” online computational audit, 2026.

****Identifier:**** [Full audit report](https://carlostoledo.co/reports/alphaevolve-community.html).

****First public date:**** 2026; the independent checking work is reported as having appeared by 15 October 2026.

****Location:**** Section 1, “Problem 60: the frontier, $n=13$ to $40$.”

****Quotation:****

> Optimality is nowhere claimed or decided

****Status:**** `read in full text`

****Found through:**** L43–L44.

****Relation to the claim:**** Independent validation of witnesses for the stricter problem.

The audit reports checking 61 sphere-or-plane-avoiding configurations in exact arithmetic, including community records up to $n=40$. It explicitly distinguishes existence certificates from optimality.

![](https://www.google.com/s2/favicons?domain=https://carlostoledo.co&sz=32)Carlos Toledo

### **Consolidated computational record**

Combining F8–F13 gives the following strongest table of reported, externally checked achievable sizes that I located.

Every number is a lower bound for $C_3(n)$, and therefore also a lower bound for $a(n)$.

- 1: Reported achievable size 1, Generalized-sphere upper bound (4n) 4
- 2: Reported achievable size 4, Generalized-sphere upper bound (4n) 8
- 3: Reported achievable size 8, Generalized-sphere upper bound (4n) 12
- 4: Reported achievable size 11, Generalized-sphere upper bound (4n) 16
- 5: Reported achievable size 14, Generalized-sphere upper bound (4n) 20
- 6: Reported achievable size 18, Generalized-sphere upper bound (4n) 24
- 7: Reported achievable size 21, Generalized-sphere upper bound (4n) 28
- 8: Reported achievable size 23, Generalized-sphere upper bound (4n) 32
- 9: Reported achievable size 26, Generalized-sphere upper bound (4n) 36
- 10: Reported achievable size 28, Generalized-sphere upper bound (4n) 40
- 11: Reported achievable size 31, Generalized-sphere upper bound (4n) 44
- 12: Reported achievable size 33, Generalized-sphere upper bound (4n) 48
- 13: Reported achievable size 36, Generalized-sphere upper bound (4n) 52
- 14: Reported achievable size 38, Generalized-sphere upper bound (4n) 56
- 15: Reported achievable size 42, Generalized-sphere upper bound (4n) 60
- 16: Reported achievable size 44, Generalized-sphere upper bound (4n) 64
- 17: Reported achievable size 46, Generalized-sphere upper bound (4n) 68
- 18: Reported achievable size 48, Generalized-sphere upper bound (4n) 72
- 19: Reported achievable size 51, Generalized-sphere upper bound (4n) 76
- 20: Reported achievable size 54, Generalized-sphere upper bound (4n) 80
- 21: Reported achievable size 56, Generalized-sphere upper bound (4n) 84
- 22: Reported achievable size 59, Generalized-sphere upper bound (4n) 88
- 23: Reported achievable size 62, Generalized-sphere upper bound (4n) 92
- 24: Reported achievable size 64, Generalized-sphere upper bound (4n) 96
- 25: Reported achievable size 66, Generalized-sphere upper bound (4n) 100
- 26: Reported achievable size 70, Generalized-sphere upper bound (4n) 104
- 27: Reported achievable size 72, Generalized-sphere upper bound (4n) 108
- 28: Reported achievable size 74, Generalized-sphere upper bound (4n) 112
- 29: Reported achievable size 76, Generalized-sphere upper bound (4n) 116
- 30: Reported achievable size 80, Generalized-sphere upper bound (4n) 120
- 31: Reported achievable size 82, Generalized-sphere upper bound (4n) 124
- 32: Reported achievable size 85, Generalized-sphere upper bound (4n) 128
- 33: Reported achievable size 86, Generalized-sphere upper bound (4n) 132
- 34: Reported achievable size 90, Generalized-sphere upper bound (4n) 136
- 35: Reported achievable size 91, Generalized-sphere upper bound (4n) 140
- 36: Reported achievable size 94, Generalized-sphere upper bound (4n) 144
- 37: Reported achievable size 96, Generalized-sphere upper bound (4n) 148
- 38: Reported achievable size 99, Generalized-sphere upper bound (4n) 152
- 39: Reported achievable size 102, Generalized-sphere upper bound (4n) 156
- 40: Reported achievable size 104, Generalized-sphere upper bound (4n) 160

****Machine-copyable lower-bound terms, offset 1****

1, 4, 8, 11, 14, 18, 21, 23, 26, 28, 31, 33, 36, 38, 42, 44, 46, 48, 51, 54, 56, 59, 62, 64, 66, 70, 72, 74, 76, 80, 82, 85, 86, 90, 91, 94, 96, 99, 102, 104

These are not an exact-value sequence. The first two values are elementary; the remaining entries are reported constructions.

Sources for the consolidated record: PatternBoost, AlphaEvolve, Cairn Commons, and the Toledo audit. ![](https://www.google.com/s2/favicons?domain=https://arxiv.org&sz=32)arXiv+2

The upper curve $4n$ applies only to $C_3(n)$. It is not a justified upper bound for your sequence.

## **III. Recreational mathematics and OEIS**

### **F14 — The circle-only problem in informal mathematical discussions**

#### **Mathematics Stack Exchange**

****Bibliographic record:**** User `user336268`, “Circle through four lattice points,” Mathematics Stack Exchange, with an answer by Nick Matteo.

****Identifier:**** [Question 2271000](https://math.stackexchange.com/questions/2271000/circle-through-four-lattice-points).

****First public date:**** Question 8 May 2017; answer 11 May 2017, edited 25 May 2017.

****Location:**** Question statement and Matteo's answer.

****Quotation:****

> Any set of $2n$ points do have at least one circle through four of the points, for $n=3,4,5,6$.

****Status:**** `read in full text`

****Found through:**** L29.

****Relation to the claim:**** Exact-value claims for the two-dimensional finite-radius-only relative.

The discussion gives the following values and constructions for the genuine-circle problem:

| $n$ | Claimed $A_2(n)$ or lower bound |
| --- | --- |
| 1 | 1 (elementary) |
| 2 | 3 (elementary) |
| 3 | 5 |
| 4 | 7 |
| 5 | 9 |
| 6 | 11 |
| 7 | $\ge14$ |

The answer explicitly distinguishes the problem from the generalized-circle problem attributed to Erdős. ![](https://www.google.com/s2/favicons?domain=https://math.stackexchange.com&sz=32)Mathematics Stack Exchange

I did not find exhaustive-search certificates or a proof for all the asserted upper bounds in this discussion. These should be treated as informal computational claims pending verification.

#### **MathOverflow**

A December 2018 discussion by Joseph O'Rourke concerns configurations avoiding three collinear and four concyclic points.

****Status:**** `read in full text` for the question statement.

****Relation to the claim:**** The planar $B_2(n)$ variant, a stronger general-position requirement.

![](https://www.google.com/s2/favicons?domain=https://mathoverflow.net&sz=32)MathOverflow

### **F15 — OEIS neighbouring entries**

****Found through:**** L05–L12, L27.

The OEIS native search and entry retrieval endpoints repeatedly returned access errors. The findings below are therefore based on indexed OEIS content, not successful independent retrieval of all live entries.

| Entry | Indexed subject | Relation |
| --- | --- | --- |
| [A000769](https://oeis.org/A000769) | No-three-in-line problem in the square grid | Planar affine relative |
| [A280537](https://oeis.org/A280537) | No-four-coplanar problem in the cubic grid | Three-dimensional affine relative |
| [A399138](https://oeis.org/A399138) | Maximum number of points in a cubic grid with no three collinear | Cubic-grid relative |
| [A399894](https://oeis.org/A399894) | Planar avoidance of isosceles trapezia and four collinear points | Weaker proxy for generalized-circle avoidance |

Indexed material for A280537 cites the 2016 Al Zimmermann non-coplanar-points programming contest. Indexed material for A399138 cross-references A000769, A280537, A157882 and A393939. ![](https://www.google.com/s2/favicons?domain=https://oeis.org&sz=32)OEIS+2

A399138 is an OEIS contribution associated with Aleksei Kudriashov; I count it only as existing OEIS material, not independent prior art.

The indexed record for A399894 reports the terms

$$
1,3,5,7,10,13,15,17,20,22,\ldots
$$

and identifies a September 2026 contribution by Azmi C. Özgen. Its apparent definition is the trapezium proxy, not the full circle-avoidance condition. ![](https://www.google.com/s2/favicons?domain=https://oeis.org&sz=32)OEIS

****Status:**** `not opened` for the live OEIS entries; indexed excerpts inspected.

There was also a historical search lead involving A395821 and A395623. Indexed deletion-list material mentions A395821, but I could not retrieve a reliable live or historical record establishing its mathematical definition. I do not assign either identifier to a cospherical extremal sequence.

****OEIS conclusion:**** No indexed entry was found that I could confidently identify as $A_3(n)$. Nor could I conclusively establish the live-entry status of $C_3(n)$. Pending drafts, revision histories and the complete cross-reference network remain unchecked.

## **IV. Mathematical synthesis for the claim-sheet definition**

This section contains deductions made during this search. They are not represented as previously published theorems or independent discoveries by the cited authors.

### **1. A stronger sphere-only lower bound follows from the literature**

Combining F4 and F6 gives

$$
\boxed{A_d(n)\ge n^{2-3/(d+1)-o(1)}}
$$

for fixed $d\ge3$.

In particular,

$$
\boxed{a(n)\ge n^{5/4-o(1)}.}
$$

I did not locate this exponent explicitly stated for the sphere-only cubic-grid problem in the retrieved literature.

#### **Derivation**

Embed $[n]^2$ into $[n]^d$. Within this plane, the forbidden configurations are $d+2$ points on a circle.

By Ghosal–Goenka–Keevash, Theorem 1.3, the number of cyclic quadruples is $\Theta(n^5)$.

By the lattice-circle bound quoted as Lemma 8 in Suk–White, a circle contains at most

$$
n^{o(1)}
$$

points of the planar grid. Every concyclic $(d+2)$-tuple contains a cyclic quadruple, which determines its circle. Consequently, the number of forbidden $(d+2)$-subsets is at most

$$
n^{5+o(1)}.
$$

Select each of the $n^2$ planar grid points independently with probability $p$, and delete one point from each surviving forbidden subset.

The expected retained cardinality is at least

$$
pn^2-p^{d+2}n^{5+o(1)}.
$$

Taking $p$ of order $n^{-3/(d+1)-o(1)}$, with the implicit factors chosen so that the deletion term is smaller than the selection term, yields the stated bound.

The two literature inputs are directly available in full text. ![](https://www.google.com/s2/favicons?domain=https://link.springer.com&sz=32)Springer Nature Link+1

This deduction should receive independent mathematical checking before publication, although the alteration argument is short.

### **2. The two cubic-grid problems have different asymptotic orders**

### **Sphere or hyperplane**

$$
C_3(n)=\Theta(n)
$$

Published theorem: Dong–Xu, 2025.

### **Genuine spheres only**

$$
n^{5/4-o(1)}\le A_3(n)=O(n^2)
$$

Lower bound deduced above; upper-bound order published by Suk–White.

This distinction has an important consequence:

$$
\frac{A_3(n)}{C_3(n)}\longrightarrow\infty.
$$

Thus the exclusion of planes is not a minor change in wording. It produces an extremal problem that is asymptotically different.

It also establishes that a linear upper bound imported from the existing generalized-sphere literature cannot be correct for $a(n)$.

### **3. An elementary improvement of the finite upper bound**

Suk–White give $A_d(n)\le d(d+1)n^2$. Choosing the center of the grid, instead of the origin outside the grid, sharpens the constant.

For odd $n$, squared distances from the center are integers between zero and $d(n-1)^2/4$. The center itself contributes at most one point. Every positive-distance shell contributes at most $d+1$ points.

Hence

$$
A_d(n)\le
1+\frac{d(d+1)(n-1)^2}{4},
\qquad n\text{ odd}.
$$

For even $n$, distances from the half-integral center occupy squared-radius levels separated by integer multiples of two. This gives

$$
A_d(n)\le(d+1)
\left(1+\left\lfloor
\frac{dn(n-2)}8
\right\rfloor\right).
$$

In dimension three:

$$
a(n)\le
\begin{cases}
1+3(n-1)^2,&n\text{ odd},\\
4\left(1+\left\lfloor
\frac{3n(n-2)}8
\right\rfloor\right),&n\text{ even}.
\end{cases}
$$

These are elementary derived bounds, not identified published formulas.

They immediately give $a(3)\le13$ and $a(4)\le16$, for example.

### **4. A simple small-grid distinction:** $a(3)\ge9$

Consider the entire planar $3\times3$ grid embedded in the cubic grid.

![](data:image/svg+xml;charset=utf-8,%3Csvg%20font-family%3D%22-apple-system-body%2C%20ui-sans-serif%2C%20-apple-system%2C%20system-ui%2C%20%26quot%3BSegoe%20UI%26quot%3B%2C%20Helvetica%2C%20%26quot%3BApple%20Color%20Emoji%26quot%3B%2C%20Arial%2C%20sans-serif%2C%20%26quot%3BSegoe%20UI%20Emoji%26quot%3B%2C%20%26quot%3BSegoe%20UI%20Symbol%26quot%3B%22%20font-weight%3D%22400%22%20data-d-component%3D%22svg%22%20fill%3D%22currentColor%22%20style%3D%22color%3Argb(13%2C%2013%2C%2013)%22%20viewBox%3D%220%200%20340%20235%22%20width%3D%22100%25%22%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%3E%3Cg%3E%3Cline%20x1%3D%2270%22%20y1%3D%22165%22%20x2%3D%22210%22%20y2%3D%22165%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22102%22%20y1%3D%22147%22%20x2%3D%22242%22%20y2%3D%22147%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22134%22%20y1%3D%22129%22%20x2%3D%22274%22%20y2%3D%22129%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%2270%22%20y1%3D%22165%22%20x2%3D%22134%22%20y2%3D%22129%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22140%22%20y1%3D%22165%22%20x2%3D%22204%22%20y2%3D%22129%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22210%22%20y1%3D%22165%22%20x2%3D%22274%22%20y2%3D%22129%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.65%22%20stroke-width%3D%221%22%2F%3E%3C%2Fg%3E%3Cg%3E%3Cline%20x1%3D%2270%22%20y1%3D%22116%22%20x2%3D%22210%22%20y2%3D%22116%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22102%22%20y1%3D%2298%22%20x2%3D%22242%22%20y2%3D%2298%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22134%22%20y1%3D%2280%22%20x2%3D%22274%22%20y2%3D%2280%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%2270%22%20y1%3D%22116%22%20x2%3D%22134%22%20y2%3D%2280%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22140%22%20y1%3D%22116%22%20x2%3D%22204%22%20y2%3D%2280%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22210%22%20y1%3D%22116%22%20x2%3D%22274%22%20y2%3D%2280%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3C%2Fg%3E%3Cg%3E%3Cline%20x1%3D%2270%22%20y1%3D%2267%22%20x2%3D%22210%22%20y2%3D%2267%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22102%22%20y1%3D%2249%22%20x2%3D%22242%22%20y2%3D%2249%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22134%22%20y1%3D%2231%22%20x2%3D%22274%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%2270%22%20y1%3D%2267%22%20x2%3D%22134%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22140%22%20y1%3D%2267%22%20x2%3D%22204%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3Cline%20x1%3D%22210%22%20y1%3D%2267%22%20x2%3D%22274%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.28%22%20stroke-width%3D%221%22%2F%3E%3C%2Fg%3E%3Cpolygon%20points%3D%2270%2C165%20210%2C165%20274%2C129%20134%2C129%22%20fill%3D%22%2316a34a%22%20fill-opacity%3D%220.12%22%20stroke%3D%22%2316a34a%22%20stroke-opacity%3D%220.65%22%2F%3E%3Cline%20x1%3D%2270%22%20y1%3D%22165%22%20x2%3D%2270%22%20y2%3D%2267%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%2270%22%20cy%3D%22116%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%2270%22%20cy%3D%2267%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%2270%22%20cy%3D%22165%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22102%22%20y1%3D%22147%22%20x2%3D%22102%22%20y2%3D%2249%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22102%22%20cy%3D%2298%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22102%22%20cy%3D%2249%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22102%22%20cy%3D%22147%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22134%22%20y1%3D%22129%22%20x2%3D%22134%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22134%22%20cy%3D%2280%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22134%22%20cy%3D%2231%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22134%22%20cy%3D%22129%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22140%22%20y1%3D%22165%22%20x2%3D%22140%22%20y2%3D%2267%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22140%22%20cy%3D%22116%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22140%22%20cy%3D%2267%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22140%22%20cy%3D%22165%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22172%22%20y1%3D%22147%22%20x2%3D%22172%22%20y2%3D%2249%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22172%22%20cy%3D%2298%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22172%22%20cy%3D%2249%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22172%22%20cy%3D%22147%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22204%22%20y1%3D%22129%22%20x2%3D%22204%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22204%22%20cy%3D%2280%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22204%22%20cy%3D%2231%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22204%22%20cy%3D%22129%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22210%22%20y1%3D%22165%22%20x2%3D%22210%22%20y2%3D%2267%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22210%22%20cy%3D%22116%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22210%22%20cy%3D%2267%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22210%22%20cy%3D%22165%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22242%22%20y1%3D%22147%22%20x2%3D%22242%22%20y2%3D%2249%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22242%22%20cy%3D%2298%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22242%22%20cy%3D%2249%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22242%22%20cy%3D%22147%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Cline%20x1%3D%22274%22%20y1%3D%22129%22%20x2%3D%22274%22%20y2%3D%2231%22%20stroke%3D%22%238794a2%22%20stroke-opacity%3D%220.25%22%20stroke-dasharray%3D%223%204%22%2F%3E%3Ccircle%20cx%3D%22274%22%20cy%3D%2280%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22274%22%20cy%3D%2231%22%20r%3D%223%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.35%22%2F%3E%3Ccircle%20cx%3D%22274%22%20cy%3D%22129%22%20r%3D%226%22%20fill%3D%22%2316a34a%22%2F%3E%3Ctext%20x%3D%22170%22%20y%3D%22214%22%20font-size%3D%2212%22%20text-anchor%3D%22middle%22%20fill%3D%22currentColor%22%3ENine%20selected%20points%20on%20one%20face%3C%2Ftext%3E%3C%2Fsvg%3E)Valid for the genuine-sphere formulation; immediately invalid for the sphere-or-plane formulation.

No circle contains five points of a $3\times3$ grid.

One way to see this is that five such points would require occupancy $2,2,1$ among its three columns. The two pairs must have the same midpoint height. In a three-point column, that forces the same pair of heights. The resulting possible circles through those four points contain no grid point in the remaining column, as is checked from the two possible column separations and the two possible height separations.

Since a genuine sphere intersects the face plane in at most a circle, all nine points are admissible.

Therefore,

$$
\boxed{9\le a(3)\le13.}
$$

This is an elementary observation from the present search, not an exact computation.

In particular, the value $C_3(3)=8$ reported by the recent exact-search project cannot be used as $a(3)$.

Combining the elementary shell upper bounds with the existing witnesses gives the following useful initial search intervals:

| $n$ | Lower bound for $a(n)$ | Upper bound for $a(n)$ | Status |
| --- | --- | --- | --- |
| 1 | 1 | 1 | Exact |
| 2 | 4 | 4 | Exact |
| 3 | 9 | 13 | Unresolved |
| 4 | 11 | 16 | Unresolved |
| 5 | 14 | 49 | Unresolved |
| 6 | 18 | 40 | Unresolved |
| 7 | 21 | 109 | Unresolved |
| 8 | 23 | 76 | Unresolved |
| 9 | 26 | 193 | Unresolved |
| 10 | 28 | 124 | Unresolved |

The non-monotone upper-bound column arises because odd and even grids have different available concentric squared-radius levels. Monotonicity of $a(n)$ can be used to tighten some of these bounds further.

### **5. The planar genuine-circle case**

The known lower bounds for the generalized-circle case automatically apply to the circle-only case.

An upper bound of the same order also holds for the genuine-circle problem without imposing a collinearity condition.

To see this, consider unordered pairs of selected points within each horizontal row. Two different rows cannot contain pairs with the same horizontal midpoint: those four points would form a cyclic isosceles trapezium.

A row containing $k\ge2$ points determines at least $2k-3$ distinct pair sums. Across all rows, only $2n-3$ pair-sum values are available.

Accounting also for singleton and empty rows gives

$$
A_2(n)\le\left\lfloor\frac{5n-3}{2}\right\rfloor.
$$

This is the same form as Thiele's generalized-circle upper bound, with an argument that does not require the exclusion of collinear quadruples.

Together with F7a, this gives

$$
\boxed{
2n-o(n)\le C_2(n)\le A_2(n)
\le \left\lfloor\frac{5n-3}{2}\right\rfloor.
}
$$

For the circle-only case, therefore, linear order of growth remains correct. The superlinear separation appears in higher dimensions.

### **6. Recommended exact predicate for Athanor's computation**

This is critical to avoiding accidental duplication of the stricter computational projects.

For a five-point set $T=\{p_1,\ldots,p_5\}$, where $p_i=(x_i,y_i,z_i)$, genuine cosphericity is equivalent to consistency of

$$
2c\cdot(p_i-p_1)
=\|p_i\|^2-\|p_1\|^2,
\quad i=2,\ldots,5,
$$

for an unknown center $c\in\mathbb R^3$.

Let $M$ be the $4\times3$ matrix of coefficients and $b$ the right-hand side. Then the exact forbidden-configuration predicate is

$$
\boxed{\operatorname{rank}(M)
=\operatorname{rank}([M\mid b]).}
$$

For distinct points, consistency automatically gives a positive radius.

By contrast, the commonly used determinant condition

$$
\det
\begin{pmatrix}
1&x_1&y_1&z_1&\|p_1\|^2\\
1&x_2&y_2&z_2&\|p_2\|^2\\
1&x_3&y_3&z_3&\|p_3\|^2\\
1&x_4&y_4&z_4&\|p_4\|^2\\
1&x_5&y_5&z_5&\|p_5\|^2
\end{pmatrix}=0
$$

also detects coplanar configurations that need not lie on a circle.

![](data:image/svg+xml;charset=utf-8,%3Csvg%20font-family%3D%22-apple-system-body%2C%20ui-sans-serif%2C%20-apple-system%2C%20system-ui%2C%20%26quot%3BSegoe%20UI%26quot%3B%2C%20Helvetica%2C%20%26quot%3BApple%20Color%20Emoji%26quot%3B%2C%20Arial%2C%20sans-serif%2C%20%26quot%3BSegoe%20UI%20Emoji%26quot%3B%2C%20%26quot%3BSegoe%20UI%20Symbol%26quot%3B%22%20font-weight%3D%22400%22%20data-d-component%3D%22svg%22%20fill%3D%22currentColor%22%20style%3D%22color%3Argb(13%2C%2013%2C%2013)%22%20viewBox%3D%220%200%20160%20145%22%20width%3D%22100%25%22%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%3E%3Cellipse%20cx%3D%2280%22%20cy%3D%2269%22%20rx%3D%2265%22%20ry%3D%2255%22%20fill%3D%22%2316a34a%22%20fill-opacity%3D%220.045%22%20stroke%3D%22%238794a2%22%20stroke-dasharray%3D%224%204%22%2F%3E%3Cellipse%20cx%3D%2280%22%20cy%3D%2269%22%20rx%3D%2252%22%20ry%3D%2237%22%20fill%3D%22none%22%20stroke%3D%22%2316a34a%22%20stroke-width%3D%221.5%22%2F%3E%3Ccircle%20cx%3D%22116.2287488860526%22%20cy%3D%2242.45782463671766%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%22126.6721006979412%22%20cy%3D%2285.31449261229919%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2272.61619567163275%22%20cy%3D%22105.62508630689231%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2228.764457260849248%22%20cy%3D%2275.32105556625861%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2255.718497483524196%22%20cy%3D%2236.28154087783223%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3C%2Fsvg%3E)

****Concyclic coplanar points****

Forbidden by both definitions.

![](data:image/svg+xml;charset=utf-8,%3Csvg%20font-family%3D%22-apple-system-body%2C%20ui-sans-serif%2C%20-apple-system%2C%20system-ui%2C%20%26quot%3BSegoe%20UI%26quot%3B%2C%20Helvetica%2C%20%26quot%3BApple%20Color%20Emoji%26quot%3B%2C%20Arial%2C%20sans-serif%2C%20%26quot%3BSegoe%20UI%20Emoji%26quot%3B%2C%20%26quot%3BSegoe%20UI%20Symbol%26quot%3B%22%20font-weight%3D%22400%22%20data-d-component%3D%22svg%22%20fill%3D%22currentColor%22%20style%3D%22color%3Argb(13%2C%2013%2C%2013)%22%20viewBox%3D%220%200%20160%20145%22%20width%3D%22100%25%22%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%3E%3Cpolygon%20points%3D%2210%2C98%20105%2C98%20148%2C35%2053%2C35%22%20fill%3D%22%238794a2%22%20fill-opacity%3D%220.1%22%20stroke%3D%22%238794a2%22%2F%3E%3Ccircle%20cx%3D%2240%22%20cy%3D%2278%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2265%22%20cy%3D%2278%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2290%22%20cy%3D%2278%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%2270%22%20cy%3D%2248%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3Ccircle%20cx%3D%22115%22%20cy%3D%2260%22%20r%3D%224.3%22%20fill%3D%22%2316a34a%22%2F%3E%3C%2Fsvg%3E)

****Nonconcyclic coplanar points****

Allowed by Athanor; forbidden by the generalized definition.

Consequently, a solver that merely enumerates zero lifted determinants will compute $C_3(n)$, not $a(n)$.

For a SAT or integer-programming proof, the forbidden hyperedges must be enumerated using the sphere-only consistency predicate, preferably in exact arithmetic.

## **Answers**

### **Q1. Is the statement, or a stronger one, already established?**

****Answer:**** The problem itself is already explicitly posed. Exact nontrivial maxima for the sphere-only cubic-grid version were not located.

Suk and White formulate the same problem in the concluding remarks of their December 2024 preprint / 2025 conference paper and give general-dimensional bounds.

The literature for the stricter variant is extensive. It includes a complete determination of its asymptotic order and numerous computational constructions.

There are also reported small-grid optimality proofs for that stricter variant, but they do not solve the claim-sheet problem.

****Confidence:**** High for the prior posing; medium for the absence of published exact sphere-only values.

****Findings:**** F2–F6, F8–F13.

### **Q2. Is the sequence already in OEIS?**

****Answer:**** No matching entry was located in the accessible indexed material. A definitive negative answer is not established.

The neighbouring OEIS entries concern collinearity, coplanarity and planar trapezium avoidance. None of the retrieved descriptions was a match for the exact sphere-only cubic-grid problem.

However, access restrictions prevented direct numerical searches, complete cross-reference traversal, inspection of revision histories and pending drafts.

The fingerprint $1,4$ alone is insufficient to identify an entry reliably.

****Confidence:**** Low to medium.

****Findings:**** F15; L05–L12 and L27.

### **Q3. Is the claim contradicted anywhere?**

****Answer:**** No contradiction was found to $a(1)=1$ or $a(2)=4$, and no verified previously published nontrivial exact sphere-only term was found.

Several apparent disagreements disappear after definitions are normalized:

| Apparent conflict | Explanation |
| --- | --- |
| Reported value 8 for $n=3$, versus $a(3)\ge9$ | Different treatment of coplanarity |
| Claimed upper bound $4n$, versus sphere-only superlinear lower bound | $4n$ applies to $C_3(n)$ |
| Different AI-generated sizes for the same $n$ | Improved existence records, not contradictory optimality results |
| Planar proxy terms exceeding circle-avoidance terms | The proxy excludes fewer cyclic configurations |
| Statements that the generalized-sphere order remains unknown | Superseded by Dong–Xu's 2025 result |

In particular, the historical lower bounds quoted in PatternBoost and AlphaEvolve should not be treated as the current theoretical frontier.

****Confidence:**** High concerning the definitional distinctions; medium concerning completeness of the contradiction search.

****Findings:**** F4–F15.

### **Q4. Is the object known under another name or in another field?**

****Answer:**** Yes. Its principal literature context is the no-$(d+2)$-on-a-sphere problem, but this name is most commonly used for the generalized-sphere version.

Related formulations occur in discrete geometry, finite-field constructions, affine general position, paraboloid lifting and computational degeneracy avoidance.

I found no separate terminology under which the exact sphere-only cubic-grid maxima were established.

The computational-geometry lifting formulation is especially dangerous as a source of false equivalence: the standard zero determinant detects both spheres and hyperplanes.

****Confidence:**** High for the identified mathematical equivalences and distinctions; medium for completeness across neighbouring fields.

****Findings:**** F2–F9, F12–F14.

### **Q5. Is someone working on it now?**

****Answer:**** Yes, very actively on its closest relatives.

The last 24 months contain significant work by Suk–White, Dong–Xu, Ghosal–Goenka–Keevash, the AlphaEvolve authors, the July and September 2026 planar papers, and multiple independent computational projects.

1. ****November–December 2024****
   PatternBoost publishes small cubic-grid constructions; Suk and White explicitly pose the sphere-only variant.
2. ****June–September 2025****
   Dong–Xu settle the generalized-sphere order of growth; Ghosal–Goenka–Keevash develop stronger configuration-counting results.
3. ****November 2025****
   AlphaEvolve improves cubic-grid constructions through $n=12$.
4. ****June–September 2026****
   Community projects extend the computational frontier. New theoretical work improves planar lower bounds and establishes extensible configurations.
5. ****October–November 2026****
   Independent certificate audits report checked configurations through $n=40$.

I did ****not**** find equally explicit evidence of an active independent project computing exact maxima for the sphere-only $A_3(n)$ definition.

This is an important distinction, but it does not exclude unpublished or poorly indexed concurrent work.

****Confidence:**** High for current activity on the generalized-sphere problem; medium to low for absence of concurrent sphere-only exact computation.

****Findings:**** F4–F13.

## **Verdict**

partly-known

The finite-radius sphere-only extremal problem is already present in the mathematical literature, explicitly posed by Suk and White in December 2024 and published in 2025. General bounds are known, and an improved sphere-only lower bound appears to follow from combining two published results. However, this search found no verified publication containing a nontrivial sequence of exact sphere-only cubic-grid maxima. The substantial existing computational tables concern the mathematically different sphere-or-plane problem. Subject to a successful subsequent OEIS clearance, computing and certifying the exact terms of $A_3(n)$ appears to be a legitimate new contribution rather than a repetition of those tables.

### **Recommended framing for a future OEIS submission**

Retain the claim-sheet definition rather than silently adopting the more conventional generalized-sphere definition.

A suitable sequence name would be:

> Maximum number of points in an $n\times n\times n$ integer grid with no five points on a common sphere of positive finite radius.

The comments should explicitly permit nonconcyclic coplanar configurations and distinguish the entry from the generalized-sphere problem.

The primary mathematical reference should be Suk–White, particularly the concluding remarks. Dong–Xu, Ghosal–Goenka–Keevash, PatternBoost and AlphaEvolve are important related references.

The defensible novelty claim is ****new exact numerical results for a previously posed problem****, not introduction of the problem itself.

## **Not covered**

The following limitations prevent this report from being a complete prior-art clearance under every requirement of the lab's protocol.

| Outstanding item | Limitation |
| --- | --- |
| OEIS live numerical search | Native search requests failed |
| OEIS pending drafts | Not accessible |
| OEIS revision histories | Not successfully retrieved |
| OEIS complete cross-reference traversal | Incomplete |
| Numerical middle runs | No sufficiently long claim-sheet fingerprint exists |
| zbMATH Open | Indexed searches attempted; native database access unsuccessful |
| Google Scholar | Native search unsuccessful |
| OpenAlex citation graph | API retrieval unsuccessful |
| Semantic Scholar and Crossref | Indexed searches only; no exhaustive citation graph |
| Backward and forward citation closure | Substantial chasing completed, but fixed-point closure not established |
| Guy's original Problem F3 | Historical attribution recovered through later citations, original problem pages not verified |
| Thiele's dissertation | Full text not retrieved |
| Thiele's 1995 journal paper | Full text not retrieved |
| Brass–Moser–Pach scanned pages | Text extracted; visual page retrieval failed |
| Guo's exact-search report | Original article returned HTTP 410; secondary report inspected |
| LRAT optimality certificates | Not independently executed |
| Community construction certificates | Reported audits inspected, not independently replayed |
| Zenodo | Deposit leads located, actual deposits not exhaustively examined |
| SeqFan archive | Indexed searching only, not a complete archive traversal |
| Erdős Problems | Partial search, no exhaustive catalogue verification |
| Other languages | Limited German, French and Russian searches; no systematic Chinese, Japanese, Hungarian or Polish search |
| Additional fields | No exhaustive coding-theory, crystallographic or physics bibliography |
| Unpublished work | Inaccessible by definition |
| Search-log metrics | Exact database hit totals and complete per-query screening counts unavailable |

No lab-owned page was used as independent prior art. No external posting, registration, correspondence or modification was performed.

I also made an explicit methodological decision to distinguish published theorems, informal computational assertions, reported certificates and mathematical deductions made during the search. In particular, the $n^{5/4-o(1)}$ sphere-only lower bound and the sharpened concentric-shell bounds are deductions presented for independent checking, not claims that I found those precise statements in a publication.

****Priority for the next search pass:**** obtain several certified nontrivial exact terms for $a(n)$, repeat the OEIS numerical and historical searches with those fingerprints, and retrieve Thiele's dissertation. Those three steps would address the most consequential remaining uncertainty about originality.
