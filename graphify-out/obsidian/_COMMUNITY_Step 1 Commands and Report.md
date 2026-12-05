---
type: community
members: 15
---

# Step 1 Commands and Report

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[cli.cpp|apps/fg/cli.cpp]]: 5
- [[reportsP1|docs/reports/P1.md]]: 4
- names from outside the repository: 3
- [[README|README.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
<!-- context:end -->

## Members
- [[Current state step 1 is done, stopped at GATE S1]] - concept - docs/TASKS.md
- [[Largest file (5.83 MB) fg inspect --json takes 129 ms and 24.1 MB of peak memory]] - concept - docs/reports/P1.md
- [[Step 1 done fg inspect, fg view and the engine API]] - concept - README.md
- [[U17 the view index calls a file without a solid no solid, not failed]] - rationale - docs/DECISIONS.md
- [[Views of the public files 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)]] - concept - docs/reports/P1.md
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - concept - docs/reports/P1.md
- [[html_text()_1]] - code - apps/fg/cli.cpp
- [[index_page()]] - code - apps/fg/cli.cpp
- [[inspect()]] - code - apps/fg/cli.cpp
- [[reportsP1]] - document - docs/reports/P1.md
- [[run()_2]] - code - apps/fg/cli.cpp
- [[string_19]] - code
- [[string_view_12]] - code
- [[vector_19]] - code
- [[view()]] - code - apps/fg/cli.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Step_1_Commands_and_Report
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 5 edges to [[_COMMUNITY_Cost Plan and README]]
- 3 edges to [[_COMMUNITY_Inspect Report Contract]]
- 3 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 2 edges to [[_COMMUNITY_View Index Entries]]
- 2 edges to [[_COMMUNITY_Engine Facade]]
- 2 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_P1 Work Items]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 1 edge to [[_COMMUNITY_Bounding Box Reach]]

## Top bridge nodes
- [[reportsP1]] - degree 10, connects to 6 communities
- [[inspect()]] - degree 11, connects to 5 communities
- [[view()]] - degree 11, connects to 4 communities
- [[Current state step 1 is done, stopped at GATE S1]] - degree 6, connects to 3 communities
- [[index_page()]] - degree 7, connects to 2 communities