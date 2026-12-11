---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 100"
location: "L94"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Module cache (fg::cache): spatial index interface and implementations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | brep (new) | `fg::brep` | neutral B-rep data, topology validation, the face-set kernel: closest point on trimmed faces, in-trim test, sign, face hierarchy | core, prim |

Open in VS Code: [docs/ARCHITECTURE.md:94](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:94)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [EXTRACTED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_100