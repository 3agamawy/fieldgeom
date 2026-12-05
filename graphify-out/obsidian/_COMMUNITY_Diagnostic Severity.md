---
type: community
members: 16
---

# Diagnostic Severity

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[diagnostic.cpp|src/core/diagnostic.cpp]]: 6
- names from outside the repository: 5
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 5
<!-- context:end -->

## Members
- [[dot-add()]] - code - include/fieldgeom/core/diagnostic.h
- [[DiagnosticsDiagnostics()]] - code - src/core/diagnostic.cpp
- [[Diagnosticsadd()]] - code - src/core/diagnostic.cpp
- [[Diagnosticsadd_once()]] - code - src/core/diagnostic.cpp
- [[Diagnosticscount()]] - code - src/core/diagnostic.cpp
- [[Error_1]] - code - include/fieldgeom/core/diagnostic.h
- [[Info]] - code - include/fieldgeom/core/diagnostic.h
- [[Severity]] - code - include/fieldgeom/core/diagnostic.h
- [[Warning]] - code - include/fieldgeom/core/diagnostic.h
- [[diagnostic.cpp]] - code - src/core/diagnostic.cpp
- [[size_t_5]] - code
- [[string_24]] - code
- [[string_view_15]] - code
- [[to_string()_4]] - code - src/core/diagnostic.cpp
- [[uint32_t_15]] - code
- [[uint64_t_13]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostic_Severity
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Diagnostic Record]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 126]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Topology Reader]]

## Top bridge nodes
- [[Severity]] - degree 10, connects to 4 communities
- [[diagnostic.cpp]] - degree 9, connects to 4 communities
- [[Diagnosticsadd()]] - degree 9, connects to 3 communities
- [[Diagnosticsadd_once()]] - degree 8, connects to 2 communities
- [[Diagnosticscount()]] - degree 4, connects to 1 community