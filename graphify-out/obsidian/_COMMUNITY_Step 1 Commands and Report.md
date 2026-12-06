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
- names from outside the repository: 4
- [[reportsP1|docs/reports/P1.md]]: 3
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 2
- [[docsTASKS|docs/TASKS.md]]: 2
- [[README|README.md]]: 1
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
<!-- context:end -->

## Members
- [[Largest file (5.83 MB) fg inspect --json takes 129 ms and 24.1 MB of peak memory]] - concept - docs/reports/P1.md
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - concept - docs/TASKS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[Step 1 done fg inspect, fg view and the engine API]] - concept - README.md
- [[Step 3 finish the view]] - concept - docs/COST_PLAN.md
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - concept - docs/COST_PLAN.md
- [[What exists after P1 the reader, fg inspect, fg view, the engine facade]] - concept - docs/reports/P1.md
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[html_text()_1]] - code - apps/fg/cli.cpp
- [[index_page()]] - code - apps/fg/cli.cpp
- [[inspect()]] - code - apps/fg/cli.cpp
- [[reportsP1]] - document - docs/reports/P1.md
- [[run()_2]] - code - apps/fg/cli.cpp
- [[string_30]] - code
- [[string_view_17]] - code
- [[vector_33]] - code
- [[view()]] - code - apps/fg/cli.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Step_1_Commands_and_Report
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 13]]
- 6 edges to [[_COMMUNITY_Community 10]]
- 5 edges to [[_COMMUNITY_Community 124]]
- 4 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Engine Facade]]
- 3 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_View Index Entries]]
- 2 edges to [[_COMMUNITY_Python Tools and Fixtures]]
- 2 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 136]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_Community 148]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]

## Top bridge nodes
- [[reportsP1]] - degree 10, connects to 7 communities
- [[The view (fg view) one self-contained offline HTML page per model under outview]] - degree 9, connects to 5 communities
- [[inspect()]] - degree 11, connects to 4 communities
- [[view()]] - degree 11, connects to 3 communities
- [[index_page()]] - degree 7, connects to 3 communities