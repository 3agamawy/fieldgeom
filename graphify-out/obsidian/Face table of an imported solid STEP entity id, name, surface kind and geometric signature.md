---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L905"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Face table of an imported solid: STEP entity id, name, surface kind and geometric signature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
> **7.5 GPU bricks and local frames (P3)**
>
> Each leaf cell (brick) has an origin kept in float64 on the CPU. Before upload, everything the
> brick needs is re-expressed relative to that origin in float64 and then rounded to FP32: primitive
> parameters, and for a face set the surface frames, edge curves and vertex data of the faces on the
> brick's list. Where a formula would subtract two large nearly equal numbers (for example a point's
> distance from the axis of a large cylinder minus its radius), the item is uploaded in a rearranged
> form whose large constant part was cancelled in float64. Each brick carries an error budget,
> computed in float64 when the brick is built, which the GPU adds to every `error_bound` it returns.
>
> The P3 pass criterion is that every GPU result lies within the stated bound of the CPU reference
> result for the same point. What bound FP32 can hold on real parts is a P3 measurement, not a claim.
>
> Built in step 4 for one solid (`brep/bricks.h`, `gpu/brick_engine.h`): measured on five public
> parts, every stated bound is below 0.001 mm (`reports/STEP4.md`; `DECISIONS.md`, G1 to G9).
>

Open in VS Code: [docs/ARCHITECTURE.md:906](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:906)
<!-- context:end -->

## Connections
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - `semantically_similar_to` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293