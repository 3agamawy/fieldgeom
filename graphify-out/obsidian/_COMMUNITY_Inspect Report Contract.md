---
type: community
members: 7
---

# Inspect Report Contract

**Members:** 7 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 1
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
<!-- context:end -->

## Members
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Inspect_Report_Contract
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
- [[The inspection tool fg inspect file --json]] - degree 5, connects to 3 communities
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - degree 5, connects to 3 communities
- [[StoredReport]] - degree 5, connects to 2 communities
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - degree 5, connects to 2 communities