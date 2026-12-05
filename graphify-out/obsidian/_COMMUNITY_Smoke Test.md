---
type: community
members: 3
---

# Smoke Test

**Members:** 3 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 2
- [[smoke_test.cpp|tests/smoke_test.cpp]]: 1
<!-- context:end -->

## Members
- [[Smoke]] - code
- [[TEST()_1]] - code - tests/smoke_test.cpp
- [[VersionMatchesBuild]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Smoke_Test
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]

## Top bridge nodes
- [[TEST()_1]] - degree 3, connects to 1 community