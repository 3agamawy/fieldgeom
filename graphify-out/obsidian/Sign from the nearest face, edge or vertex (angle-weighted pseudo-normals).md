---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L369"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** STEP states which faces share each edge and vertex, so nothing has to be searched for or inferred

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf
> **4.4 Sign**
>
> For a closed, consistently oriented shell, the sign at `p` follows from its closest point `q`
> alone. Bærentzen and Aanæs 2005 prove this for triangle meshes:
>
> | The closest point is | Normal used |
> |---|---|
> | inside a face | the face's outward normal at `q` |
> | on an edge | the sum of the outward normals of the two faces that share the edge, at `q` |
> | at a vertex | the sum of the outward normals of the faces around the vertex, each weighted by the angle of that face's corner there |
> | the apex of a cone | the cone's axis, pointing out of the solid (the limit of the vertex rule) |
>
> `p` is outside when `(p - q) . normal > 0`. STEP states which faces share each edge and vertex, so
> nothing has to be searched for or inferred.
>
> Why this carries over from triangles to curved faces (my own argument, to be tested): whether `p`
> is inside depends only on the tangent planes of the faces at `q`, because the straight segment from
> `q` to `p` meets no other part of the boundary. The curved faces can therefore be replaced by their
> tangent planes at `q`, which is the triangle case.
>
> Where the rule cannot decide: an edge or vertex where two faces fold back onto each other, so that
> their normals cancel. Such features are found at import and marked. For a closest point on one of
> them the leaf uses the fallback.
>
> **Fallback and independent check.** Counting boundary crossings along straight rays from `p`. The
> kernel already has what it needs for that (ray against plane, cylinder, cone, sphere and torus,
> followed by the in-trim test). It is used in three places: at the marked features, as a
> second opinion in the tests, and in the P6 report on real files. If real files show gaps that ray
> counting cannot tolerate, the generalized winding number is the replacement (Jacobson 2013;
> Spainhour and Weiss 2025 for curved faces). It is not the primary method because it is global,
> approximate and slow: one accelerated example in Spainhour 2026 takes about two seconds for 125,000
> points on 14 CPU threads.
>
> **Checks at import.** A shell is accepted as closed and oriented when every edge is used exactly
> twice, once in each direction. The Euler characteristic is computed and reported. Whether the
> normals point outward is checked by evaluating the sign at a point outside the bounding box. An
> outer shell that turns out to be inside out is reported and read as the bounded solid. Void shells
> of a solid with cavities are expected to face the other way.
>

Open in VS Code: [docs/ARCHITECTURE.md:369](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:369)

Groups it belongs to:

- Sign and containment of an imported solid: pseudo-normals first, ray parity and winding numbers as checks: with [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]], [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]], [[Jacobson, Kavan, Sorkine-Hornung 2013 Generalized Winding Numbers]], [[Spainhour, Weiss 2025 Containment Queries over Trimmed NURBS via Generalized Winding Numbers]], [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]]
<!-- context:end -->

## Connections
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - `cites` [EXTRACTED]
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - `references` [EXTRACTED]
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `references` [EXTRACTED]
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `semantically_similar_to` [INFERRED]
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - `references` [INFERRED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - `semantically_similar_to` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics