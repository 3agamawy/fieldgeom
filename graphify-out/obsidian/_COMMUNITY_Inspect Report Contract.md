---
type: community
members: 10
---

# Inspect Report Contract

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[specsP1|docs/specs/P1.md]]: 4
- names from outside the repository: 1
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[report_test.cpp|tests/report_test.cpp]]: 1
<!-- context:end -->

## Members
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Not in P1 distance, sign, B-spline evaluation, display, face matching, writing STEP]] - concept - docs/specs/P1.md
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[specsP1]] - document - docs/specs/P1.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Inspect_Report_Contract
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 3 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 2 edges to [[_COMMUNITY_View Page and Decisions]]
- 2 edges to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]
- 1 edge to [[_COMMUNITY_Exchange-File Parser]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Brief, Phases and Plan]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Reference Rules and Papers]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]

## Top bridge nodes
- [[specsP1]] - degree 13, connects to 9 communities
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - degree 5, connects to 3 communities
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - degree 4, connects to 3 communities
- [[StoredReport]] - degree 5, connects to 2 communities