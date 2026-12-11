---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L415"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Fallback and independent check: ray crossing parity; the generalized winding number is the replacement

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

Open in VS Code: [docs/ARCHITECTURE.md:415](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:415)
<!-- context:end -->

## Connections
- [[Barill et al. 2018 Fast Winding Numbers for Soups and Clouds]] - `conceptually_related_to` [INFERRED]
- [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]] - `references` [INFERRED]
- [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]] - `cites` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `cites` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_2