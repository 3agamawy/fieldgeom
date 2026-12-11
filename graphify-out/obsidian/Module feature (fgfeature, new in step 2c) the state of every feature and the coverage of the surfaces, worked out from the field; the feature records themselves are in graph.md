---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 100"
location: "L96"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Module feature (fg::feature, new in step 2c): the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | compile | `fg::compile` | lowering a graph to a program (tape), pruned sub-programs | graph, prim, brep, sweep |

Open in VS Code: [docs/ARCHITECTURE.md:96](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:96)
<!-- context:end -->

## Connections
- [[L15 a new module, feature (fgfeature), above eval and beside query in the layering]] - `references` [EXTRACTED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_100