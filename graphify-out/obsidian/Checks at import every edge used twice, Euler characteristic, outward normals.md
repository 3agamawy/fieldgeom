---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L424"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Checks at import: every edge used twice, Euler characteristic, outward normals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> - **Sphere and torus: the known places** come from the boundary point nearest to a probe. The
>   probe is on the left or the right of the edge there, and that says inside or outside. On a torus
>   this is used only closer to the boundary than 0.9 of the smaller of the tube's radius and the
>   hole's, where a ball touches the torus in one place only. (My own argument.) The probes on a
>   torus are twelve fixed places and a short step to either side of the middle of every edge, so
>   that a small patch is found wherever it lies.
> - **Torus: any boundary.** When the face is no rectangle in the two angles, three rings are used:
>   circles round the axis at three fixed tube angles. A point is carried along its tube circle to a
>   ring and along the ring to a known place, and its side changes with every crossing on the way.

Open in VS Code: [docs/ARCHITECTURE.md:424](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:424)
<!-- context:end -->

## Connections
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[check()]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_168