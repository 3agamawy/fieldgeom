---
type: community
members: 10
---

# Units Reader

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_units.cpp|src/step/reader_units.cpp]]: 5
- names from outside the repository: 3
- [[docsTASKS|docs/TASKS.md]]: 1
- [[reader_impl.h|src/step/reader_impl.h]]: 1
<!-- context:end -->

## Members
- [[dot-unit_factor()]] - code - src/step/reader_impl.h
- [[Context_4]] - code
- [[P1.5 units and contexts]] - concept - docs/TASKS.md
- [[Readercontext_of()]] - code - src/step/reader_units.cpp
- [[Readerunit_factor()]] - code - src/step/reader_units.cpp
- [[lower()]] - code - src/step/reader_units.cpp
- [[reader_units.cpp]] - code - src/step/reader_units.cpp
- [[si_exponent()]] - code - src/step/reader_units.cpp
- [[string_25]] - code
- [[string_view_16]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Units_Reader
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Reader Main Pass]]
- 7 edges to [[_COMMUNITY_Geometry Reader]]
- 5 edges to [[_COMMUNITY_Assembly Reader]]
- 4 edges to [[_COMMUNITY_Reader Core]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]

## Top bridge nodes
- [[Readerunit_factor()]] - degree 19, connects to 4 communities
- [[Readercontext_of()]] - degree 11, connects to 4 communities
- [[reader_units.cpp]] - degree 8, connects to 2 communities
- [[dot-unit_factor()]] - degree 3, connects to 1 community
- [[P1.5 units and contexts]] - degree 2, connects to 1 community