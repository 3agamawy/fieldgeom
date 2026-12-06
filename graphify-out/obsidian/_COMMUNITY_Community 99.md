---
type: community
members: 19
---

# Community 99

**Members:** 19 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - concept - docs/reports/P1.md
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - concept - docs/TASKS.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R3 a saved view (draughting model) places nothing]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]] - concept - apps/fg/view_page.html
- [[StoredReport]] - code - tests/report_test.cpp
- [[TestWithParamstdstring]] - code
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[The inspection tool fg inspect file --json]] - concept - docs/specs/P1.md
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_99
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Community 58]]
- 4 edges to [[_COMMUNITY_Community 83]]
- 4 edges to [[_COMMUNITY_Community 34]]
- 3 edges to [[_COMMUNITY_Community 61]]
- 2 edges to [[_COMMUNITY_Community 75]]
- 2 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 2 edges to [[_COMMUNITY_Explainer Pages]]
- 2 edges to [[_COMMUNITY_Expected Geometry Data]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Fixture Shell Emission]]
- 1 edge to [[_COMMUNITY_Byte Sources]]
- 1 edge to [[_COMMUNITY_Community 106]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_Community 28]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Community 8]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 3 communities
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - degree 6, connects to 3 communities
- [[The inspection tool fg inspect file --json]] - degree 5, connects to 3 communities
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - degree 5, connects to 3 communities
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - degree 4, connects to 2 communities