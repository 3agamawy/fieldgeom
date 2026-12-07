---
type: community
members: 13
---

# Community 169

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]] - rationale - apps/fg/view_page.html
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
- 4 edges to [[_COMMUNITY_Community 133]]
- 2 edges to [[_COMMUNITY_Community 152]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 2 edges to [[_COMMUNITY_Community 24]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 92]]
- 1 edge to [[_COMMUNITY_Community 137]]
- 1 edge to [[_COMMUNITY_Community 76]]
- 1 edge to [[_COMMUNITY_Community 110]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Community 96]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 3]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 5 communities
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
- [[The inspection tool fg inspect file --json]] - degree 5, connects to 3 communities
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - degree 5, connects to 3 communities
- [[StoredReport]] - degree 5, connects to 2 communities