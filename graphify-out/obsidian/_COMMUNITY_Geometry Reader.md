---
type: community
members: 24
---

# Geometry Reader

**Members:** 24 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 11
- [[reader_geometry.cpp|src/step/reader_geometry.cpp]]: 9
- names from outside the repository: 2
- [[reader_assembly.cpp|src/step/reader_assembly.cpp]]: 2
<!-- context:end -->

## Members
- [[dot-direction3()]] - code - src/step/reader_impl.h
- [[dot-follow_item()]] - code - src/step/reader_impl.h
- [[dot-follow_optional()]] - code - src/step/reader_impl.h
- [[dot-frame()]] - code - src/step/reader_impl.h
- [[dot-get()]] - code - src/step/reader_impl.h
- [[dot-is()]] - code - src/step/reader_impl.h
- [[dot-number()_1]] - code - src/step/reader_impl.h
- [[dot-point3()]] - code - src/step/reader_impl.h
- [[dot-remember()]] - code - src/step/reader_impl.h
- [[dot-role()]] - code - src/step/reader_impl.h
- [[Context_3]] - code
- [[Inst_1]] - code - src/step/reader_impl.h
- [[Readercurve()]] - code - src/step/reader_geometry.cpp
- [[Readerdirection3()]] - code - src/step/reader_geometry.cpp
- [[Readerframe()]] - code - src/step/reader_geometry.cpp
- [[Readerplaceholder_curve()]] - code - src/step/reader_geometry.cpp
- [[Readerplaceholder_surface()]] - code - src/step/reader_geometry.cpp
- [[Readerpoint3()]] - code - src/step/reader_geometry.cpp
- [[Readerrep_has_item()]] - code - src/step/reader_assembly.cpp
- [[Readerscan_items()]] - code - src/step/reader_assembly.cpp
- [[Readerspline()]] - code - src/step/reader_geometry.cpp
- [[Readersurface()]] - code - src/step/reader_geometry.cpp
- [[reader_geometry.cpp]] - code - src/step/reader_geometry.cpp
- [[uint32_t_8]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Geometry_Reader
SORT file.name ASC
```

## Connections to other communities
- 40 edges to [[_COMMUNITY_Reader Main Pass]]
- 36 edges to [[_COMMUNITY_Assembly Reader]]
- 28 edges to [[_COMMUNITY_Reader Core]]
- 19 edges to [[_COMMUNITY_Topology Reader]]
- 7 edges to [[_COMMUNITY_Vectors and Frames]]
- 7 edges to [[_COMMUNITY_Exchange-File Records]]
- 7 edges to [[_COMMUNITY_Units Reader]]
- 6 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Surface and Curve Kinds]]
- 2 edges to [[_COMMUNITY_Entity Lookup]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]

## Top bridge nodes
- [[Inst_1]] - degree 51, connects to 9 communities
- [[Readercurve()]] - degree 24, connects to 5 communities
- [[dot-is()]] - degree 20, connects to 5 communities
- [[dot-get()]] - degree 18, connects to 5 communities
- [[Readerframe()]] - degree 16, connects to 4 communities