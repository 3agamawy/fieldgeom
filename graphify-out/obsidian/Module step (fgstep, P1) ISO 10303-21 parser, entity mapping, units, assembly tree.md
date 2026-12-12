---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L100"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Module step (fg::step, P1): ISO 10303-21 parser, entity mapping, units, assembly tree

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | query | `fg::query` | probe, closest point, casts, slices, clearance, deviation, mass properties; since Phase 1.5 the curvature of the one face that wins at a point (`curvature.h`, step #10); since Phase 2 the certified height search of C1 (`highest_point`) | cache |

Open in VS Code: [docs/ARCHITECTURE.md:100](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:100)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[part21.h]] - `implements` [INFERRED]
- [[reader.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3