---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 293"
location: "L71"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Licence | Planned for | Reaches customers |
> |---|---|---|---|
> | Node.js 26.14.0 with npm | MIT. Two setup scripts of its ICU part mention the GPL, with an exception for such use | in use since P4: running the UI build tools and tests | No |

Open in VS Code: [docs/DECISIONS.md:83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:83)
<!-- context:end -->

## Connections
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [INFERRED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `references` [EXTRACTED]
- [[Museth 2021 NanoVDB]] - `conceptually_related_to` [EXTRACTED]
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - `conceptually_related_to` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [INFERRED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293