---
type: community
members: 8
---

# Community 356

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - concept - docs/ARCHITECTURE.md
- [[Criterion 34 passes four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered]] - concept - docs/reports/P2.md
- [[E11 the tolerance of a solid stays one number; one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm; a tolerance for each edge is not built]] - rationale - docs/DECISIONS.md
- [[E3 a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason]] - rationale - docs/DECISIONS.md
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - rationale - docs/DECISIONS.md
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - concept - docs/specs/P2.md
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - concept - docs/reports/P2.md
- [[The widest certified bound comes from the files' own gaps one NIST file's fitted edge misses its sphere by 0.0506 mm, and the whole solid then has a bound of 0.101 mm]] - concept - docs/reports/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_356
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Community 201]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 211]]

## Top bridge nodes
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - degree 5, connects to 1 community
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - degree 4, connects to 1 community
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - degree 3, connects to 1 community
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - degree 2, connects to 1 community
- [[E3 a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason]] - degree 2, connects to 1 community