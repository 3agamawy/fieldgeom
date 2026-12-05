---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L402"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Checks at import: every edge used twice, Euler characteristic, outward normals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> **Checks at import.** A shell is accepted as closed and oriented when every edge is used exactly
> twice, once in each direction. The Euler characteristic is computed and reported. Whether the
> normals point outward is checked by evaluating the sign at a point outside the bounding box. An
> outer shell that turns out to be inside out is reported and read as the bounded solid. Void shells
> of a solid with cavities are expected to face the other way.

Open in VS Code: [docs/ARCHITECTURE.md:402](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:402)
<!-- context:end -->

## Connections
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[check()_1]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics