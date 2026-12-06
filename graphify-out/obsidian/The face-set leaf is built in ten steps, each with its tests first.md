---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L38"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# The face-set leaf is built in ten steps, each with its tests first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built › 2.1 Foundation (the part of the old M1 spec that is not about sweeps)
> - **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
>   union can only report "certified" through the witness check, so P2 needs it.
> - **The revolved 2D profile moves out.** Only tools need it (C1), or revolution surfaces (P5). It
>   is built with whichever comes first.

Open in VS Code: [docs/specs/P2.md:38](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:38)
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `references` [INFERRED]
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - `references` [INFERRED]
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - `references` [INFERRED]
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - `references` [INFERRED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [INFERRED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [INFERRED]
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `references` [INFERRED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [INFERRED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity