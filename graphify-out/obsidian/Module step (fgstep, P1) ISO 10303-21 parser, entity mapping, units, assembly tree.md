---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L99"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Module step (fg::step, P1): ISO 10303-21 parser, entity mapping, units, assembly tree

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | import | step (new, P1) | `fg::step` | ISO 10303-21 parser, mapping of AP203, AP214 and AP242 entities to B-rep data, units, assembly tree | core, brep, io |

Open in VS Code: [docs/ARCHITECTURE.md:99](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:99)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[part21.h]] - `implements` [INFERRED]
- [[reader.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity