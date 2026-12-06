---
type: community
members: 9
---

# Diagnostic Record

**Members:** 9 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 8
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[Diagnostic]] - code - include/fieldgeom/core/diagnostic.h
- [[code_4]] - code - include/fieldgeom/core/diagnostic.h
- [[effect]] - code - include/fieldgeom/core/diagnostic.h
- [[entity_id_1]] - code - include/fieldgeom/core/diagnostic.h
- [[entity_type_1]] - code - include/fieldgeom/core/diagnostic.h
- [[line_3]] - code - include/fieldgeom/core/diagnostic.h
- [[message]] - code - include/fieldgeom/core/diagnostic.h
- [[severity_1]] - code - include/fieldgeom/core/diagnostic.h
- [[uint32_t_27]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Diagnostic_Record
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Diagnostics Counts]]
- 3 edges to [[_COMMUNITY_Community 101]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 2 edges to [[_COMMUNITY_Community 27]]
- 1 edge to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]

## Top bridge nodes
- [[Diagnostic]] - degree 23, connects to 9 communities