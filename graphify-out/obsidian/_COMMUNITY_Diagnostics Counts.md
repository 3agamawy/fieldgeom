---
type: community
members: 22
---

# Diagnostics Counts

**Members:** 22 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 15
- names from outside the repository: 6
- [[diagnostic.cpp|src/core/diagnostic.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-add_once()]] - code - include/fieldgeom/core/diagnostic.h
- [[dot-by_code()]] - code - include/fieldgeom/core/diagnostic.h
- [[dot-count()]] - code - include/fieldgeom/core/diagnostic.h
- [[dot-has_errors()]] - code - include/fieldgeom/core/diagnostic.h
- [[dot-total()]] - code - include/fieldgeom/core/diagnostic.h
- [[CodeCount]] - code - include/fieldgeom/core/diagnostic.h
- [[Counts]] - code - include/fieldgeom/core/diagnostic.h
- [[Diagnostics]] - code - include/fieldgeom/core/diagnostic.h
- [[Diagnosticsby_code()]] - code - src/core/diagnostic.cpp
- [[code_3]] - code - include/fieldgeom/core/diagnostic.h
- [[kept]] - code - include/fieldgeom/core/diagnostic.h
- [[kept_1]] - code - include/fieldgeom/core/diagnostic.h
- [[less]] - code
- [[map]] - code
- [[max_per_code_]] - code - include/fieldgeom/core/diagnostic.h
- [[size_t_2]] - code
- [[string_11]] - code
- [[total]] - code - include/fieldgeom/core/diagnostic.h
- [[total_1]] - code - include/fieldgeom/core/diagnostic.h
- [[totals_]] - code - include/fieldgeom/core/diagnostic.h
- [[uint64_t_5]] - code
- [[vector_14]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostics_Counts
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Diagnostic Severity]]
- 6 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 4 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Diagnostic Record]]
- 3 edges to [[_COMMUNITY_Exchange-File Parser]]
- 3 edges to [[_COMMUNITY_Reader Main Pass]]
- 2 edges to [[_COMMUNITY_Topology Checks]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_Importer Interface]]
- 1 edge to [[_COMMUNITY_Generated-File Test Cases]]
- 1 edge to [[_COMMUNITY_Importer Tests]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Real Files Tests]]

## Top bridge nodes
- [[Diagnostics]] - degree 46, connects to 17 communities
- [[dot-total()]] - degree 8, connects to 4 communities
- [[dot-has_errors()]] - degree 5, connects to 3 communities
- [[uint64_t_5]] - degree 6, connects to 2 communities
- [[Diagnosticsby_code()]] - degree 4, connects to 1 community