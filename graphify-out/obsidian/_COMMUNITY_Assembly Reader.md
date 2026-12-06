---
type: community
members: 26
---

# Assembly Reader

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[reader_assembly.cpp|src/step/reader_assembly.cpp]]: 11
- names from outside the repository: 6
- [[reader_impl.h|src/step/reader_impl.h]]: 6
- [[reader_geometry.cpp|src/step/reader_geometry.cpp]]: 2
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
<!-- context:end -->

## Members
- [[dot-context_of()]] - code - src/step/reader_impl.h
- [[dot-placement_frame()]] - code - src/step/reader_impl.h
- [[dot-product_name()]] - code - src/step/reader_impl.h
- [[dot-rep_has_item()]] - code - src/step/reader_impl.h
- [[dot-solid()]] - code - src/step/reader_impl.h
- [[dot-src()]] - code - src/step/reader_impl.h
- [[Readeradd_occurrence()]] - code - src/step/reader_assembly.cpp
- [[Readeradopt()]] - code - src/step/reader_assembly.cpp
- [[Readerbuild_part()]] - code - src/step/reader_assembly.cpp
- [[Readercomponent_for_group()]] - code - src/step/reader_assembly.cpp
- [[Readercomponent_for_product()]] - code - src/step/reader_assembly.cpp
- [[Readerloose_solids()]] - code - src/step/reader_assembly.cpp
- [[Readerplaceholder_curve()]] - code - src/step/reader_geometry.cpp
- [[Readerplaceholder_surface()]] - code - src/step/reader_geometry.cpp
- [[Readerplacement_from_mapped_item()]] - code - src/step/reader_assembly.cpp
- [[Readerplacement_from_relationship()]] - code - src/step/reader_assembly.cpp
- [[Readerremove_cycles()]] - code - src/step/reader_assembly.cpp
- [[Transform_2]] - code
- [[int32_t_3]] - code
- [[inverse()]] - code - include/fieldgeom/core/vec.h
- [[pair_key()]] - code - src/step/reader_assembly.cpp
- [[reader_assembly.cpp]] - code - src/step/reader_assembly.cpp
- [[uint32_t_17]] - code
- [[uint32_t_18]] - code
- [[uint64_t_10]] - code
- [[vector_27]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Assembly_Reader
SORT file.name ASC
```

## Connections to other communities
- 39 edges to [[_COMMUNITY_Geometry Reader]]
- 20 edges to [[_COMMUNITY_Reader Core]]
- 7 edges to [[_COMMUNITY_Community 18]]
- 3 edges to [[_COMMUNITY_Community 112]]
- 3 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 3 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Surface and Curve Kinds]]
- 2 edges to [[_COMMUNITY_Community 99]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Community 79]]
- 1 edge to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 124]]

## Top bridge nodes
- [[reader_assembly.cpp]] - degree 25, connects to 11 communities
- [[Readerplacement_from_relationship()]] - degree 18, connects to 5 communities
- [[Readerplacement_from_mapped_item()]] - degree 11, connects to 4 communities
- [[Readerplaceholder_curve()]] - degree 6, connects to 4 communities
- [[Readerplaceholder_surface()]] - degree 6, connects to 4 communities