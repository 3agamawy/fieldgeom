---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 204"
location: "L424"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_204
---

# Checks at import: every edge used twice, Euler characteristic, outward normals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> Where the rule cannot decide: an edge or vertex where two faces fold back onto each other, so that
> their normals cancel. Such features are found at import and marked. For a closest point on one of
> them the leaf uses the fallback.

Open in VS Code: [docs/ARCHITECTURE.md:424](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:424)
<!-- context:end -->

## Connections
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[check()]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_204