---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 133"
location: "L910"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Not given yet: a stable face name across re-imports, and names for the pieces of a split face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache › 7.5 GPU bricks and local frames (P3)
> Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, everything the
> brick needs is re-expressed relative to that origin in float64 and then rounded to FP32: primitive
> parameters, and for a face set the surface frames, edge curves and vertex data of the faces on the
> brick's list. Where a formula would subtract two large nearly equal numbers (for example a point's
> distance from the axis of a large cylinder minus its radius), the item is uploaded in a rearranged
> form whose large constant part was cancelled in float64. Each brick carries an error budget,
> computed in float64 when the brick is built, which the GPU adds to every `error_bound` it returns.

Open in VS Code: [docs/ARCHITECTURE.md:910](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:910)
<!-- context:end -->

## Connections
- [[C5 matching faces between two exports of the same part]] - `conceptually_related_to` [INFERRED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `cites` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_133