---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 100"
location: "L92"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Module compile (fg::compile): lowering a graph to a program (tape)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | graph | `fg::graph` | nodes, parameters, editing, validation, distance-class inference, serialization, diff; from step 2c the feature records, the commands and their history | core |

Open in VS Code: [docs/ARCHITECTURE.md:92](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:92)
<!-- context:end -->

## Connections
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [INFERRED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [EXTRACTED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - `references` [EXTRACTED]
- [[Module prim (fgprim) one kernel per primitive]] - `references` [EXTRACTED]
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_100