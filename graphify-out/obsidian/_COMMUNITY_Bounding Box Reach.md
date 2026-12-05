---
type: community
members: 25
---

# Bounding Box Reach

**Members:** 25 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[tessellate.h|include/fieldgeom/brep/tessellate.h]]: 11
- [[spline_test.cpp|tests/spline_test.cpp]]: 5
- names from outside the repository: 3
- [[tessellate.cpp|src/brep/tessellate.cpp]]: 2
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[reportsP1|docs/reports/P1.md]]: 1
<!-- context:end -->

## Members
- [[Arc]] - code - include/fieldgeom/brep/tessellate.h
- [[Fault]] - code - tests/spline_test.cpp
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[Reach]] - code - include/fieldgeom/brep/tessellate.h
- [[Solid_2]] - code
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md
- [[a]] - code - include/fieldgeom/brep/tessellate.h
- [[arcs]] - code - include/fieldgeom/brep/tessellate.h
- [[at]] - code - tests/spline_test.cpp
- [[b]] - code - include/fieldgeom/brep/tessellate.h
- [[code_2]] - code - tests/spline_test.cpp
- [[edges_not_measured_1]] - code - include/fieldgeom/brep/tessellate.h
- [[extent_of()]] - code - src/brep/tessellate.cpp
- [[faces_beyond_edges_1]] - code - include/fieldgeom/brep/tessellate.h
- [[frame_2]] - code - include/fieldgeom/brep/tessellate.h
- [[name_10]] - code - tests/spline_test.cpp
- [[points]] - code - include/fieldgeom/brep/tessellate.h
- [[reach_of()]] - code - src/brep/tessellate.cpp
- [[t0_2]] - code - include/fieldgeom/brep/tessellate.h
- [[t1_2]] - code - include/fieldgeom/brep/tessellate.h
- [[uint32_t_7]] - code
- [[vector_9]] - code
- [[written]] - code - tests/spline_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Bounding_Box_Reach
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Vectors and Frames]]
- 4 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 2 edges to [[_COMMUNITY_View Page and Decisions]]
- 1 edge to [[_COMMUNITY_Reader Test Helpers]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[extent_of()]] - degree 14, connects to 4 communities
- [[Reach]] - degree 11, connects to 2 communities
- [[Fault]] - degree 6, connects to 2 communities
- [[reach_of()]] - degree 6, connects to 2 communities
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - degree 4, connects to 2 communities