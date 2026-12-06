---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L846"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Sweep methods: LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | brep (new) | `fg::brep` | neutral B-rep data, topology validation, the face-set kernel: closest point on trimmed faces, in-trim test, sign, face hierarchy | core, prim |

Open in VS Code: [docs/ARCHITECTURE.md:90](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:90)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[M4 continuous 5-axis swept volumes]] - `references` [EXTRACTED]
- [[Sellán, Aigerman, Jacobson 2021 Swept Volumes via Spacetime Numerical Continuation]] - `cites` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [EXTRACTED]
- [[Wang et al. 2024 Implicit Swept Volume SDF]] - `cites` [EXTRACTED]
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping