---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 152"
location: "L318"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_152
---

# Part 2d: edges on B-spline curves, hyperbolas and parabolas; 364 of 364 tests pass on both compilers; criteria 30 to 35 pass

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]]
> **Part 2d: edges on B-spline curves, hyperbolas and parabolas**
>
> Date: 2026-12-06. Measured on the same machine, MSVC and clang-cl. 364 of 364 tests pass on both
> compilers at the quick tier, without warnings, with the format check and the layering check. The
> tests of this part were also run at the full tier, the curve tests on both compilers. The
> decisions are `DECISIONS.md`, E1 to E15. 1,588 public files were available (1,493 of the BenchCAD
> edit set, 33 NIST, 58 SolidCraft, 4 STEPcode), all local and none in the repository. Your own
> files were run as well, and nothing about them is written here.
>
> **What exists**
>
> - **The curve kernel** (`include/fieldgeom/brep/bezier.h`): an edge on a B-spline curve, a
>   hyperbola or a parabola is held as Bezier pieces that say exactly what the file says. The
>   nearest point and the crossings with a plane are enclosed with certainty.
> - **The reader** takes hyperbolas and parabolas, and gives edges on B-spline curves their range.
> - **The face set** evaluates a face with such edges like any other, on all five surfaces: a
>   distance with its bound, a side, the nearest face.
> - **A torus face of any outline**, not only the rectangle in the two angles that a plain fillet
>   is.
> - **A reason for every face that is not evaluated**, in words, and where the widest gap of a
>   solid is (`brep.gap`).
>
> **Pass criteria**
>
> | # | Criterion | Result |
> |---|---|---|
> | 30 | The curve kernel | pass, on both compilers with the same numbers |
> | 31 | In-trim | pass: 269,621 points, no confident wrong answer, 0 "cannot tell" |
> | 32 | Twins | pass: 20 models, 100,000 points each |
> | 33 | Real files | pass: 0 disagreements at 3,158,380 points. The table below |
> | 34 | Refusals | pass, with one case that is stronger than asked (below) |
> | 35 | Same everywhere | pass: the digests MSVC stored are what clang-cl computes |
>
> **Criterion 30.** 1,000 seeded curves: B-spline curves of degree 1 to 11 with and without weights,
> and arcs of hyperbolas and parabolas. At 100,000 points the distance interval contained the
> distance of a slow dense search every time. The nearest point was strictly inside the curve
> 78,212 times and certainly at an end 21,746 times. The widest interval was 1.24e-9 mm, on a
> rational curve of degree 11. With 100,000 planes: 104,072 crossings were called certain, each
> showed its sign change in the dense sampling, and the widest was placed within 4.25e-8 mm. On
> 20,454 planes (20.45%) at least one place was left unsure, and there the parity of all crossings
> equalled the parity the two ends give.
>
> **Criterion 31.** The sixteen exact test models with every edge written once more as a B-spline
> curve, and four files written with such edges. On each face 3,600 seeded surface points, around
> its loops and well beyond them, are compared with a slow test: winding numbers on planes,
> cylinders and cones, the twin on spheres and tori, and the band's two heights on the ball in
> three bands. Points within 0.02 mm of a boundary are left out of the slow test, as in criterion
> 11.
>
> **Criterion 32.** The two models the criterion names, and eighteen more:
>
> | Model | Sign from the features | On the surface | Widest bound | Gap the check measured |
> |---|---|---|---|---|
> | `cylinder_cross_hole.stp` (two fitted B-spline curves) | 85,136 | 14,864 | 6.16e-5 mm | 1.54e-5 mm |
> | `cone_two_cuts.stp` (a hyperbola and a parabola) | 100,000 | 0 | 1.87e-12 mm | 5.0e-15 mm |
> | `sphere_bands.stp`, `sphere_bands_split_at_seam.stp` | 100,000 each | 0 | 3.19e-12 mm | 1.14e-12 mm |
> | the sixteen exact models as B-spline curves | 100,000 each (wedge: 73,031, the rest from rays) | 0 | 3.15e-11 mm | at most 8.0e-15 mm |
>
> No side differs from the twin's wherever the point is farther from the surface than four times
> the measured gap, and every distance agrees with the twin's closed form or its certified
>
> *… 86 more lines in the source.*

Open in VS Code: [docs/reports/P2.md:318](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:318)
<!-- context:end -->

## Connections
- [[Part 2d is done (2026-12-06) a face whose edges are B-spline curves, hyperbolas or parabolas is evaluated like any other; criteria 30 to 35 pass on both compilers; certified points on the 1,5_e6ff0681]] - `references` [EXTRACTED]
- [[Part 2d edges that are B-spline curves, hyperbolas or parabolas; a face with such an edge is evaluated like any other; B-spline surfaces and swept surfaces wait for P5]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_152