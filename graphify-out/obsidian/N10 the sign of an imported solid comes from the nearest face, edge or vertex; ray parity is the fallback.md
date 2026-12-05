---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L102"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# N10: the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Local, exact for a valid shell, and uses the topology STEP states; winding numbers are global, approximate and slow

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them  …

Open in VS Code: [docs/DECISIONS.md:102](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:102)
<!-- context:end -->

## Connections
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - `cites` [EXTRACTED]
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - `references` [INFERRED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `semantically_similar_to` [INFERRED]
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics