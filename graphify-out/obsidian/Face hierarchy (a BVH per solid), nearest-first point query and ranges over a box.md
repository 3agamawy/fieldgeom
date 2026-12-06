---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L459"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> For a query at `p`, let `u` be the distance to the nearest exact-kind face and `l` the smallest
> distance from `p` to the bounding volume of any bound-only face.

Open in VS Code: [docs/ARCHITECTURE.md:459](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:459)
<!-- context:end -->

## Connections
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - `semantically_similar_to` [INFERRED]
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - `conceptually_related_to` [INFERRED]
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - `references` [INFERRED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [INFERRED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity