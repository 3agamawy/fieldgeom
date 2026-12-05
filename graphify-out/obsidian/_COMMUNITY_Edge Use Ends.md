---
type: community
members: 2
---

# Edge Use Ends

**Members:** 2 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[gen_step_fixtures.py|tools/gen_step_fixtures.py]]: 2
<!-- context:end -->

## Members
- [[dot-ends()]] - code - tools/gen_step_fixtures.py
- [[Start and end vertex of one use of an edge.]] - rationale - tools/gen_step_fixtures.py

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Edge_Use_Ends
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Fixture Solid Builders]]

## Top bridge nodes
- [[dot-ends()]] - degree 2, connects to 1 community