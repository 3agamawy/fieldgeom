---
type: community
members: 3
---

# Community 380

**Members:** 3 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - concept - docs/specs/P1.md
- [[R9 the reader stops after a fixed amount of work per file and says so]] - rationale - docs/DECISIONS.md
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - rationale - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_380
SORT file.name ASC
```

## Connections to other communities
- 1 edge to [[_COMMUNITY_Community 239]]
- 1 edge to [[_COMMUNITY_Community 138]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 187]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Community 280]]

## Top bridge nodes
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - degree 5, connects to 3 communities
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - degree 4, connects to 3 communities
- [[R9 the reader stops after a fixed amount of work per file and says so]] - degree 3, connects to 2 communities