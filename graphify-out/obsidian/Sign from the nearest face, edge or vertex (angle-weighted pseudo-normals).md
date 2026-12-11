---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L371"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** STEP states which faces share each edge and vertex, so nothing has to be searched for or inferred

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> **Why small errors here are harmless (my own argument).** Suppose the test can be wrong only for
> points within a distance `delta` of the face's boundary. A foot point wrongly accepted is then
> within `delta` of a real boundary point, so the result is at most `delta` too small. A foot point
> wrongly rejected is within `delta` of a boundary point that the boundary term does find, so the
> result is at most `delta` too large. So `delta` is added to the error bound, and no decision near
> the boundary has to be exact. `delta` is the computed width of the undecided band, plus the file's
> tolerance where the boundary itself is uncertain (section 4.5).

Open in VS Code: [docs/ARCHITECTURE.md:371](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:371)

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

#graphify/concept #graphify/EXTRACTED #community/Community_168