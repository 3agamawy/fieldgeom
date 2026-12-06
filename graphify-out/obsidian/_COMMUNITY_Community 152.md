---
type: community
members: 11
---

# Community 152

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - concept - docs/OPEN_QUESTIONS.md
- [[As built in step 2 the volume of a bound-only face is one box]] - concept - docs/ARCHITECTURE.md
- [[E1 an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted]] - rationale - docs/DECISIONS.md
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - rationale - docs/DECISIONS.md
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - rationale - docs/DECISIONS.md
- [[Part 2d is done (2026-12-06) a face whose edges are B-spline curves, hyperbolas or parabolas is evaluated like any other; criteria 30 to 35 pass on both compilers; certified points on the 1,5_e6ff0681]] - concept - docs/TASKS.md
- [[Part 2d edges on B-spline curves, hyperbolas and parabolas; 364 of 364 tests pass on both compilers; criteria 30 to 35 pass]] - concept - docs/reports/P2.md
- [[Part 2d edges that are B-spline curves, hyperbolas or parabolas; a face with such an edge is evaluated like any other; B-spline surfaces and swept surfaces wait for P5]] - concept - docs/specs/P2.md
- [[Stopped after part 2c for the user's go on part 2d, the B-spline edge curves, which have their own gate]] - concept - docs/TASKS.md
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - rationale - docs/DECISIONS.md
- [[U22 part 2d started and its pass criteria 30 to 35 confirmed on 2026-12-06; hyperbola and parabola edges are read in it together with the B-spline edge curves]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_152
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Community 11]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Expected Edge Data]]
- 1 edge to [[_COMMUNITY_Community 120]]
- 1 edge to [[_COMMUNITY_Community 155]]

## Top bridge nodes
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - degree 4, connects to 2 communities
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - degree 4, connects to 1 community
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - degree 3, connects to 1 community
- [[U22 part 2d started and its pass criteria 30 to 35 confirmed on 2026-12-06; hyperbola and parabola edges are read in it together with the B-spline edge curves]] - degree 3, connects to 1 community
- [[E1 an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted]] - degree 2, connects to 1 community