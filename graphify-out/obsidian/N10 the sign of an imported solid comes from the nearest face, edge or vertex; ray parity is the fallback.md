---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L102"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# N10: the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Local, exact for a valid shell, and uses the topology STEP states; winding numbers are global, approximate and slow

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N9 | **An imported solid is one leaf whose value is the exact distance to its trimmed faces. It is not tessellated and not converted to a Boolean expression** | It is EXACT on both sides, where a Boolean expression is only a bound away from the surface, and every value keeps its face | Expensive after P2 |

Open in VS Code: [docs/DECISIONS.md:105](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:105)
<!-- context:end -->

## Connections
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - `cites` [EXTRACTED]
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - `references` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - `references` [INFERRED]
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `semantically_similar_to` [INFERRED]
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity