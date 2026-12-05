---
type: community
members: 23
---

# Topology Reader

**Members:** 23 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_impl.h|src/step/reader_impl.h]]: 13
- [[reader_topology.cpp|src/step/reader_topology.cpp]]: 6
- names from outside the repository: 2
- [[CMakeLists.txt|CMakeLists.txt]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
<!-- context:end -->

## Members
- [[dot-bound()]] - code - src/step/reader_impl.h
- [[dot-curve()]] - code - src/step/reader_impl.h
- [[dot-edge()]] - code - src/step/reader_impl.h
- [[dot-face()]] - code - src/step/reader_impl.h
- [[dot-flag()_1]] - code - src/step/reader_impl.h
- [[dot-follow_item()]] - code - src/step/reader_impl.h
- [[dot-missing_face()]] - code - src/step/reader_impl.h
- [[dot-set_range()]] - code - src/step/reader_impl.h
- [[dot-shell()]] - code - src/step/reader_impl.h
- [[dot-stopped()]] - code - src/step/reader_impl.h
- [[dot-surface()]] - code - src/step/reader_impl.h
- [[dot-text()_1]] - code - src/step/reader_impl.h
- [[dot-vertex()]] - code - src/step/reader_impl.h
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - rationale - CMakeLists.txt
- [[P1.6 geometry and topology into brepModel]] - concept - docs/TASKS.md
- [[Readerbound()]] - code - src/step/reader_topology.cpp
- [[Readeredge()]] - code - src/step/reader_topology.cpp
- [[Readerface()]] - code - src/step/reader_topology.cpp
- [[Readershell()]] - code - src/step/reader_topology.cpp
- [[Readersolid()]] - code - src/step/reader_topology.cpp
- [[Solid_3]] - code
- [[reader_topology.cpp]] - code - src/step/reader_topology.cpp
- [[uint32_t_14]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Topology_Reader
SORT file.name ASC
```

## Connections to other communities
- 36 edges to [[_COMMUNITY_Geometry Reader]]
- 20 edges to [[_COMMUNITY_Reader Core]]
- 18 edges to [[_COMMUNITY_Assembly Reader]]
- 4 edges to [[_COMMUNITY_Community 18]]
- 3 edges to [[_COMMUNITY_Community 16]]
- 3 edges to [[_COMMUNITY_Community 60]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Units Reader]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 120]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Surface and Curve Kinds]]
- 1 edge to [[_COMMUNITY_Edge Tessellation]]
- 1 edge to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Community 99]]
- 1 edge to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Community 103]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Community 45]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - degree 23, connects to 20 communities
- [[Readerface()]] - degree 19, connects to 5 communities
- [[dot-stopped()]] - degree 9, connects to 5 communities
- [[Readerbound()]] - degree 17, connects to 4 communities
- [[reader_topology.cpp]] - degree 15, connects to 4 communities