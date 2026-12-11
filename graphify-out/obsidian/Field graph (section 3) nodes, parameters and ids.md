---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 168"
location: "L117"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Field graph (section 3): nodes, parameters and ids

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | core | `fg` | vectors, boxes, rigid transforms, `Interval`, ids, status enums, seeded RNG, diagnostics, the progress and cancellation context | nothing |

Open in VS Code: [docs/ARCHITECTURE.md:91](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:91)
<!-- context:end -->

## Connections
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Node kinds primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep]] - `references` [EXTRACTED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168