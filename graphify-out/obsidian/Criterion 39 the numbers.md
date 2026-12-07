---
source_file: "docs/reports/STEP3.md"
type: "document"
community: "Community 199"
location: "L30"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_199
---

# Criterion 39: the numbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEP3|docs/reports/STEP3.md]] › Step 3: the view, finished
> **Criterion 39: the numbers**
>
> | Shape | Triangles | Tolerance | Farthest of the points probed while drawing | Farthest of 100,000 seeded points | Farthest true point from the drawing (5,000) |
> |---|---|---|---|---|---|
> | Small test block | 5,568 | 0.0129 mm | 0.0121 mm (16,704 points) | 0.0121 mm | 0.0121 mm |
> | Demo block | 10,888 | 0.0187 mm | 0.0182 mm (32,662) | 0.0182 mm | 0.0181 mm |
> | RC chassis | 60,230 | 0.0686 mm | 0.0677 mm (180,660) | 0.0661 mm | 0.0440 mm |
>
> The tolerance is a four-thousandth of the diagonal of the shape's box, as for curved edges. Every
> distance is an upper bound, from the engine's certified answers. On an edge, and where two faces
> coincide, nothing is certified: there it comes from one point that is certainly inside and one
> that is certainly outside, close together, with the surface between them. Each surface is closed,
> and no triangle is outside the tolerance.
>
> Not proven: points of the drawn surface between the probed ones. A wall or a gap thinner than the
> smallest cell (0.134 mm on the chassis) can be missing. The page says both.
>
> **STEP files.** `fg view --surface` draws them too, outside the criterion and not tested on the
> public folders. Three were tried: 11 to 42 s each. Where a face is not evaluated yet (B-spline
> surfaces, P5) the drawing has a hole, and the page says so.
>
> How it is built: `DECISIONS.md`, V1 to V6.

Open in VS Code: [docs/reports/STEP3.md:30](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP3.md:30)
<!-- context:end -->

## Connections
- [[Step 3 the view, finished]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_199