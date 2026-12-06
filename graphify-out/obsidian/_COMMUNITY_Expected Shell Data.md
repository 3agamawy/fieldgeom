---
type: community
members: 24
---

# Expected Shell Data

**Members:** 24 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[brepcheck.cpp|src/brep/check.cpp]]: 10
- [[vec.h|include/fieldgeom/core/vec.h]]: 4
- [[vec.cpp|src/core/vec.cpp]]: 3
- names from outside the repository: 2
- [[brepmodel.cpp|src/brep/model.cpp]]: 1
- [[spline_test.cpp|tests/spline_test.cpp]]: 1
<!-- context:end -->

## Members
- [[Closest]] - code - include/fieldgeom/query/query.h
- [[F11 closest_point gives a point only where the witness check certifies it]] - rationale - docs/DECISIONS.md
- [[Sample_10]] - code
- [[Scene_12]] - code
- [[closest_point()]] - code - src/query/query.cpp
- [[distance_5]] - code - include/fieldgeom/query/query.h
- [[error_bound_1]] - code - include/fieldgeom/query/query.h
- [[found_3]] - code - include/fieldgeom/query/query.h
- [[name()_1]] - code - apps/fg/probe.cpp
- [[number()_3]] - code - apps/fg/probe.cpp
- [[patch_3]] - code - include/fieldgeom/query/query.h
- [[point_8]] - code - include/fieldgeom/query/query.h
- [[point_error]] - code - include/fieldgeom/query/query.h
- [[probe()_1]] - code - apps/fg/probe.cpp
- [[read_points()]] - code - apps/fg/probe.cpp
- [[side_of()]] - code - apps/fg/probe.cpp
- [[status_6]] - code - include/fieldgeom/query/query.h
- [[string_47]] - code
- [[string_view_26]] - code
- [[text_of()_2]] - code - apps/fg/probe.cpp
- [[vector_53]] - code
- [[vector()_1]] - code - apps/fg/probe.cpp
- [[write_json()_1]] - code - apps/fg/probe.cpp
- [[write_text()_1]] - code - apps/fg/probe.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Shell_Data
SORT file.name ASC
```

## Connections to other communities
- 9 edges to [[_COMMUNITY_Community 30]]
- 7 edges to [[_COMMUNITY_Community 77]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_Community 72]]
- 2 edges to [[_COMMUNITY_Community 143]]
- 2 edges to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Community 120]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 139]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Fixture Shell Emission]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Community 138]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_Community 125]]
- 1 edge to [[_COMMUNITY_Community 169]]

## Top bridge nodes
- [[probe()_1]] - degree 12, connects to 6 communities
- [[Closest]] - degree 14, connects to 4 communities
- [[write_json()_1]] - degree 11, connects to 4 communities
- [[name()_1]] - degree 8, connects to 4 communities
- [[closest_point()]] - degree 6, connects to 4 communities