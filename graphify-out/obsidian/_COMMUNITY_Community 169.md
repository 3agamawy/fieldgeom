---
type: community
members: 10
---

# Community 169

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_169
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 50]]
- 3 edges to [[_COMMUNITY_Community 137]]
- 3 edges to [[_COMMUNITY_Community 133]]
- 3 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 82]]
- 1 edge to [[_COMMUNITY_Community 135]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 38]]
- 1 edge to [[_COMMUNITY_Community 225]]
- 1 edge to [[_COMMUNITY_Community 83]]
- 1 edge to [[_COMMUNITY_Community 96]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 6 communities
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
- [[The inspection tool fg inspect file --json]] - degree 5, connects to 3 communities
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - degree 5, connects to 3 communities
- [[StoredReport]] - degree 5, connects to 1 community