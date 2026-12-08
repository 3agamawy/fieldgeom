---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 197"
location: "L98"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_197
---

# Module gpu (fg::gpu, P3): CUDA backend

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | mesh (first version in step 3, for display) | `fg::mesh` | feature-preserving extraction | query |

Open in VS Code: [docs/ARCHITECTURE.md:98](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:98)
<!-- context:end -->

## Connections
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [EXTRACTED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module cache (fgcache) spatial index interface and implementations]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_197