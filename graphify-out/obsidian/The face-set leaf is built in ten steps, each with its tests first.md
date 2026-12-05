---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L38"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# The face-set leaf is built in ten steps, each with its tests first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built
> **2.2 The face-set leaf**
>
> As designed in `docs/ARCHITECTURE.md` section 4. Built in this order, each step with its tests
> first:
>
> 1. Closest point on an edge: line segment, circular arc, elliptical arc.
> 2. Foot points of the five surfaces, including the special positions (axis, centre, apex).
> 3. The in-trim test, three-valued: inside, outside, or **undecided**. Comparisons are made on
>    intervals. When one cannot be decided, the point is within a known, tiny distance of the
>    boundary, and that distance is added to the error bound. No decision is ever forced.
> 4. Distance to one face, then to a solid, by exhaustive search over the faces.
> 5. Sign from the nearest face, edge or vertex, with the per-edge and per-vertex data prepared at
>    import. Features where the rule cannot decide are marked.
> 6. The fallback and second opinion: crossing parity along rays.
> 7. The face hierarchy, and `leaf_range`.
> 8. Bound-only faces.
> 9. Assemblies: union of placed instances, instance table, witness check across instances.
> 10. The shell orientation check (sign at a point outside the bounding box).
>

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

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics