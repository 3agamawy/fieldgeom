---
type: community
members: 9
---

# P1 Work Items

**Members:** 9 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsTASKS|docs/TASKS.md]]: 6
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 2
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/P1_Work_Items
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 3 edges to [[_COMMUNITY_Modules and Layering]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Engine Facade]]
- 2 edges to [[_COMMUNITY_Cost Plan and README]]
- 2 edges to [[_COMMUNITY_No Silent Skips]]
- 2 edges to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Exchange-File Parser]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 1 edge to [[_COMMUNITY_B-rep Model Geometry]]
- 1 edge to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_EXPRESS Attribute Tool]]
- 1 edge to [[_COMMUNITY_Units Reader]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 12 communities
- [[P1.2 exchange-file parser, tests first]] - degree 3, connects to 2 communities
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - degree 3, connects to 2 communities
- [[P1.12 real files (37 public files and two of the user's)]] - degree 2, connects to 1 community
- [[P1.3 damaged-input and random-corruption tests]] - degree 2, connects to 1 community