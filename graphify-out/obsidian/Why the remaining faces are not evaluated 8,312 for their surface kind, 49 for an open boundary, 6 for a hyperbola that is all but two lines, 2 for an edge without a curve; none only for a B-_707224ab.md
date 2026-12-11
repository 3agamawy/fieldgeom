---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 294"
location: "L396"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_294
---

# Why the remaining faces are not evaluated: 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-spline curve or a parabola

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2d: edges on B-spline curves, hyperbolas and parabolas › Pass criteria
> - **Why the remaining faces are not evaluated**, counted for every face: 8,312 because the surface
>   is not a plane, cylinder, cone, sphere or torus (P5); 49 because the boundary is not closed, in
>   13 files whose loops the reader already reports as open; 6 because an edge reaches too far out
>   on its hyperbola; 2 because an edge has no curve, in a regression file made that way. **None is
>   left only because an edge is a B-spline curve or a parabola.**

Open in VS Code: [docs/reports/P2.md:396](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:396)
<!-- context:end -->

## Connections
- [[E15 the test on real files counts why every face is not evaluated by preparing each solid once more with room for all the words]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_294