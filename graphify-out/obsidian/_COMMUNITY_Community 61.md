---
type: community
members: 12
---

# Community 61

**Members:** 12 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - concept - docs/reports/P1.md
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - concept - docs/reports/P1.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R3 a saved view (draughting model) places nothing]] - rationale - docs/DECISIONS.md
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - rationale - docs/DECISIONS.md
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - rationale - docs/DECISIONS.md
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - concept - apps/fg/view_page.html
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - concept - apps/fg/view_page.html
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - concept - docs/OPEN_QUESTIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_61
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_View Page Builder]]
- 3 edges to [[_COMMUNITY_Format Sources and Process]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 4 communities
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - degree 4, connects to 2 communities
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - degree 4, connects to 2 communities
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - degree 3, connects to 2 communities
- [[Unverified the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves]] - degree 3, connects to 2 communities