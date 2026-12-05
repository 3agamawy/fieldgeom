---
type: community
members: 18
---

# Topology Reader

**Members:** 18 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 10
- [[reader_topology.cpp|src/step/reader_topology.cpp]]: 5
- names from outside the repository: 2
- [[docsTASKS|docs/TASKS.md]]: 1
<!-- context:end -->

## Members
- [[dot-bound()]] - code - src/step/reader_impl.h
- [[dot-curve()]] - code - src/step/reader_impl.h
- [[dot-edge()]] - code - src/step/reader_impl.h
- [[dot-face()]] - code - src/step/reader_impl.h
- [[dot-flag()_1]] - code - src/step/reader_impl.h
- [[dot-missing_face()]] - code - src/step/reader_impl.h
- [[dot-set_range()]] - code - src/step/reader_impl.h
- [[dot-stopped()]] - code - src/step/reader_impl.h
- [[dot-surface()]] - code - src/step/reader_impl.h
- [[dot-vertex()]] - code - src/step/reader_impl.h
- [[P1.6 geometry and topology into brepModel]] - concept - docs/TASKS.md
- [[Readerbound()]] - code - src/step/reader_topology.cpp
- [[Readeredge()]] - code - src/step/reader_topology.cpp
- [[Readerface()]] - code - src/step/reader_topology.cpp
- [[Readershell()]] - code - src/step/reader_topology.cpp
- [[Solid_3]] - code
- [[reader_topology.cpp]] - code - src/step/reader_topology.cpp
- [[uint32_t_10]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Topology_Reader
SORT file.name ASC
```

## Connections to other communities
- 19 edges to [[_COMMUNITY_Geometry Reader]]
- 17 edges to [[_COMMUNITY_Assembly Reader]]
- 15 edges to [[_COMMUNITY_Reader Core]]
- 14 edges to [[_COMMUNITY_Reader Main Pass]]
- 5 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]

## Top bridge nodes
- [[dot-stopped()]] - degree 9, connects to 6 communities
- [[Readerface()]] - degree 19, connects to 5 communities
- [[Readerbound()]] - degree 17, connects to 5 communities
- [[reader_topology.cpp]] - degree 15, connects to 5 communities
- [[Readeredge()]] - degree 18, connects to 4 communities