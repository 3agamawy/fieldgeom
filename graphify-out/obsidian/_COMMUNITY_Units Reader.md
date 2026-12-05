---
type: community
members: 7
---

# Units Reader

**Members:** 7 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_units.cpp|src/step/reader_units.cpp]]: 4
- names from outside the repository: 2
- [[reader_impl.h|src/step/reader_impl.h]]: 1
<!-- context:end -->

## Members
- [[dot-unit_factor()]] - code - src/step/reader_impl.h
- [[Readerunit_factor()]] - code - src/step/reader_units.cpp
- [[lower()]] - code - src/step/reader_units.cpp
- [[reader_units.cpp]] - code - src/step/reader_units.cpp
- [[si_exponent()]] - code - src/step/reader_units.cpp
- [[string_33]] - code
- [[string_view_20]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Units_Reader
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_Geometry Reader]]
- 3 edges to [[_COMMUNITY_Reader Core]]
- 3 edges to [[_COMMUNITY_Assembly Reader]]
- 2 edges to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Community 18]]

## Top bridge nodes
- [[reader_units.cpp]] - degree 8, connects to 5 communities
- [[Readerunit_factor()]] - degree 19, connects to 4 communities
- [[dot-unit_factor()]] - degree 3, connects to 2 communities