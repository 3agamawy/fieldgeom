---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "View Page and Decisions"
location: "L129"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/View_Page_and_Decisions
---

# R4: B-spline curves of edges are read as data, for drawing and measuring only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:129](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:129)
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `conceptually_related_to` [INFERRED]
- [[BSplineCurve]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/View_Page_and_Decisions