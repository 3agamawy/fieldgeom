---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reading List Papers"
location: "L511"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Freeform faces (P5): certified branch-and-bound over the parameter domain, after Snyder 1992

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.10 Freeform faces (P5)**
>
> A trimmed B-spline face has no closed-form foot points. P5 searches the face's parameter domain
> with certified bounds, following Snyder 1992: boxes of the domain are split, each with a lower
> bound on the distance from the control points that enclose that piece of surface, and an upper
> bound from an actual point of the face. The result has status bound-only while the two bounds
> differ by more than the requested tolerance, and becomes certified once an interval Newton step
> proves a unique foot point inside a box. Johnson and Cohen 2005 add a pruning test based on the
> range of surface normals. Surfaces of revolution and of linear extrusion reduce to a 2D profile
> problem, the same one that tool profiles pose. The `Profile2D` code is built with whichever of P5
> and C1 comes first.
>

Open in VS Code: [docs/ARCHITECTURE.md:511](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:511)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[Johnson, Cohen 2005 Distance Extrema for Spline Models Using Tangent Cones]] - `cites` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]
- [[Snyder 1992 Interval Analysis for Computer Graphics]] - `cites` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers