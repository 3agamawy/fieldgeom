---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 420"
location: "L95"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_420
---

# Item 6. Larger assemblies

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP6|docs/reports/P6.md]] › P6 report: hardening on real files
> **Item 6. Larger assemblies**
>
> No public assembly of thousands of faces is among the samples, and a shape file cannot place a STEP
> part. So a script wrote one STEP assembly of four public BenchCAD parts in five places, 6,391 faces
> once placed, 1.26 by 0.87 m. Through the viewer's service:
>
> | | Mark | Before | After |
> |---|---|---|---|
> | Load | | 0.75 s | 0.66 s |
> | Outline | 2 s | 0.22 s | 0.21 s |
> | Solid | 30 s | 2.50 s | 1.53 s |
> | A cut of 442,400 points, after the solid | 2 s | 18.1 s | 1.62 s |
> | The same before the solid, which makes the bricks | 2 s | 19.3 s | 2.84 s |
> | 10,000 probes | | 1.52 s | 0.29 s |
> | Probes with the bits of the part alone | all | 6,401 | 6,401 |
>
> - The page draws the solid by itself, so a cut comes after it: mark met. Memory: 720 MB of 4,826
>   allowed on the GPU, 1.3 GB for the program. Of the solid's points 0.14% go to the processor. Of
>   the cut's 36% do: they lie outside the cubes of the parts, which are small and far apart.
> - The time went into the reference, which asked all five parts at every point. Now it asks only
>   those that can be the nearest (decision G56).
> - Probes: 2,328 more values differ by up to 1e-12 mm, the rounding of the placement. 1,271, inside a
>   part, differ by up to 0.00064 mm: there a union states a tighter range than a part alone (0.0019
>   against 0.0026 mm each way). Both are within their bounds, and every point is certified.
>

Open in VS Code: [docs/reports/P6.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md:95)
<!-- context:end -->

## Connections
- [[P6 report hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_420