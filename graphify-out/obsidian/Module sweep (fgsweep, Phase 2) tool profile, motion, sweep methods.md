---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 100"
location: "L91"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Module sweep (fg::sweep, Phase 2): tool profile, motion, sweep methods

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | core | `fg` | vectors, boxes, rigid transforms, `Interval`, ids, status enums, seeded RNG, diagnostics, the progress and cancellation context | nothing |

Open in VS Code: [docs/ARCHITECTURE.md:91](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:91)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module prim (fgprim) one kernel per primitive]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_100