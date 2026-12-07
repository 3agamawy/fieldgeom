---
type: community
members: 32
---

# Community 120

**Members:** 32 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - concept - docs/OPEN_QUESTIONS.md
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - concept - docs/ARCHITECTURE.md
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - concept - docs/ARCHITECTURE.md
- [[As built in step 2 the volume of a bound-only face is one box]] - concept - docs/ARCHITECTURE.md
- [[Criterion 30 passes on both compilers with the same numbers 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure]] - concept - docs/reports/P2.md
- [[Criterion 31 passes 269,621 points on the faces of 20 models, no confident wrong answer, 0 cannot tell]] - concept - docs/reports/P2.md
- [[Criterion 32 passes 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm]] - concept - docs/reports/P2.md
- [[Criterion 34 passes four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered]] - concept - docs/reports/P2.md
- [[Criterion 35 passes the digests of five new models written by MSVC are what clang-cl computes]] - concept - docs/reports/P2.md
- [[E11 the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built]] - rationale - docs/DECISIONS.md
- [[E1 an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted]] - rationale - docs/DECISIONS.md
- [[E3 a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason]] - rationale - docs/DECISIONS.md
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - rationale - docs/DECISIONS.md
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - rationale - docs/DECISIONS.md
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - rationale - docs/DECISIONS.md
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - rationale - docs/DECISIONS.md
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - rationale - docs/DECISIONS.md
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - rationale - docs/DECISIONS.md
- [[P2 criterion 30, the curve kernel the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search]] - concept - docs/specs/P2.md
- [[P2 criterion 31, in-trim a surface point is on the right side of such an edge; cannot tell is allowed, a confident wrong answer fails]] - concept - docs/specs/P2.md
- [[P2 criterion 32, twins a cylinder with a cross hole and a cone cut by two planes give the same field as the same shapes made of primitives]] - concept - docs/specs/P2.md
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - concept - docs/specs/P2.md
- [[P2 criterion 35, same everywhere the stored digests of the new models are equal on MSVC and clang-cl]] - concept - docs/specs/P2.md
- [[Part 2d is done (2026-12-06) a face whose edges are B-spline curves, hyperbolas or parabolas is evaluated like any other; criteria 30 to 35 pass on both compilers; certified points on the 1,5_e6ff0681]] - concept - docs/TASKS.md
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - concept - docs/reports/P2.md
- [[Part 2d edges on B-spline curves, hyperbolas and parabolas; 364 of 364 tests pass on both compilers; criteria 30 to 35 pass]] - concept - docs/reports/P2.md
- [[Part 2d edges that are B-spline curves, hyperbolas or parabolas; a face with such an edge is evaluated like any other; B-spline surfaces and swept surfaces wait for P5]] - concept - docs/specs/P2.md
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - concept - docs/specs/P2.md
- [[Stopped after part 2c for the user's go on part 2d, the B-spline edge curves, which have their own gate]] - concept - docs/TASKS.md
- [[The widest certified bound comes from the files' own gaps one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm]] - concept - docs/reports/P2.md
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - rationale - docs/DECISIONS.md
- [[U22 part 2d started and its pass criteria 30 to 35 confirmed on 2026-12-06; hyperbola and parabola edges are read in it together with the B-spline edge curves]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_120
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 38]]
- 3 edges to [[_COMMUNITY_Community 91]]
- 2 edges to [[_COMMUNITY_Community 25]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 2 edges to [[_COMMUNITY_Community 86]]
- 2 edges to [[_COMMUNITY_Community 104]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Community 26]]

## Top bridge nodes
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - degree 5, connects to 2 communities
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - degree 4, connects to 2 communities
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - degree 7, connects to 1 community
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - degree 5, connects to 1 community
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - degree 4, connects to 1 community