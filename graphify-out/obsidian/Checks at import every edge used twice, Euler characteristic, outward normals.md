---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L403"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Checks at import: every edge used twice, Euler characteristic, outward normals

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.4 Sign
> **Fallback and independent check.** Counting boundary crossings along straight rays from `p`. The
> kernel already has what it needs for that (ray against plane, cylinder, cone, sphere and torus,
> followed by the in-trim test). It is used in three places: at the marked features, as a
> second opinion in the tests, and in the P6 report on real files. If real files show gaps that ray
> counting cannot tolerate, the generalized winding number is the replacement (Jacobson 2013;
> Spainhour and Weiss 2025 for curved faces). It is not the primary method because it is global,
> approximate and slow: one accelerated example in Spainhour 2026 takes about two seconds for 125,000
> points on 14 CPU threads.

Open in VS Code: [docs/ARCHITECTURE.md:404](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:404)
<!-- context:end -->

## Connections
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - `references` [EXTRACTED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[check()_1]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity