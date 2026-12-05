---
type: community
members: 22
---

# Step 1 Commands and Report

**Members:** 22 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[cli.cpp|apps/fg/cli.cpp]]: 5
- [[reportsP1|docs/reports/P1.md]]: 5
- names from outside the repository: 3
- [[README|README.md]]: 3
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 3
- [[docsTASKS|docs/TASKS.md]]: 2
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[Current state step 1 is done, stopped at GATE S1]] - concept - docs/TASKS.md
- [[Largest file (5.83 MB) fg inspect --json takes 129 ms and 24.1 MB of peak memory]] - concept - docs/reports/P1.md
- [[Measured in December 2026 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings]] - concept - README.md
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - concept - docs/reports/P1.md
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - concept - docs/TASKS.md
- [[Phase 1 build plan in the current order (steps 1 to 4, Gate S1)]] - concept - README.md
- [[Step 1 done fg inspect, fg view and the engine API]] - concept - README.md
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - concept - docs/COST_PLAN.md
- [[Step 3 finish the view]] - concept - docs/COST_PLAN.md
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - concept - docs/COST_PLAN.md
- [[U17 the view index calls a file without a solid no solid, not failed]] - rationale - docs/DECISIONS.md
- [[Views of the public files 6 loaded fully, 30 partly, 1 has no solid (tessellated geometry only)]] - concept - docs/reports/P1.md
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - concept - docs/reports/P1.md
- [[html_text()_1]] - code - apps/fg/cli.cpp
- [[index_page()]] - code - apps/fg/cli.cpp
- [[inspect()]] - code - apps/fg/cli.cpp
- [[reportsP1]] - document - docs/reports/P1.md
- [[run()_2]] - code - apps/fg/cli.cpp
- [[string_26]] - code
- [[string_view_16]] - code
- [[vector_26]] - code
- [[view()]] - code - apps/fg/cli.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Step_1_Commands_and_Report
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 10]]
- 6 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 4 edges to [[_COMMUNITY_View Page Builder]]
- 4 edges to [[_COMMUNITY_Format Sources and Process]]
- 3 edges to [[_COMMUNITY_Engine Facade]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 2 edges to [[_COMMUNITY_View Index Entries]]
- 2 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Inspect Report Contract]]
- 2 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Build Script and M0]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]

## Top bridge nodes
- [[inspect()]] - degree 11, connects to 4 communities
- [[reportsP1]] - degree 10, connects to 4 communities
- [[view()]] - degree 11, connects to 3 communities
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - degree 9, connects to 3 communities
- [[index_page()]] - degree 7, connects to 2 communities