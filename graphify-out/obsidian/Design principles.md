---
source_file: "README.md"
type: "concept"
community: "Community 168"
location: "L128"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_168
---

# Design principles

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Why fields, and why on the GPU › 7. Why fields through the whole stack
> Today a design is translated at every stage: tessellated for display, exported as a mesh to CAM,
> exported again for inspection. Each copy adds error and loses the identity of the faces. With a
> field, every stage asks the same function, so there is one copy of the geometry and nothing to
> translate. That is why fieldgeom uses fields from design to inspection. The values shown are
> typical examples, not measurements.
>

Open in VS Code: [README.md:311](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:311)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Every result carries an error bound]] - `references` [INFERRED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [INFERRED]
- [[README]] - `references` [EXTRACTED]
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - `references` [INFERRED]
- [[Sign convention negative inside (union = min)]] - `references` [INFERRED]
- [[Source of truth analytic composite fields]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_168