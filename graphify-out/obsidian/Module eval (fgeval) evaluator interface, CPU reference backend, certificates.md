---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 197"
location: "L93"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_197
---

# Module eval (fg::eval): evaluator interface, CPU reference backend, certificates

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | boundary (new, 2026-12-07) | `fg::boundary` | the faces, edges and corners of a part designed here, worked out from its program as a read-only `brep` solid with exact distances (`DECISIONS.md`, U33 and G32) | compile |

Open in VS Code: [docs/ARCHITECTURE.md:93](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:93)
<!-- context:end -->

## Connections
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [INFERRED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module cache (fgcache) spatial index interface and implementations]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [EXTRACTED]
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_197