---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L779"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Subdivision: a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
> **7.3 Subdivision**
>
> A cell is split when its pruned program has more than a set number of leaves or faces and it is not
> at the maximum depth. Sullivan 2012 found 4 to work well for milling. The number is a tunable and
> the benchmarks will sweep it. The hierarchy is wide and shallow (several levels of 4 x 4 x 4 or
> 8 x 8 x 8) because that is what maps to a GPU (Keeter 2020, Barbier 2025). Cells that are certainly
> inside or certainly outside keep only their range.
>

Open in VS Code: [docs/ARCHITECTURE.md:779](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:779)
<!-- context:end -->

## Connections
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `cites` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics