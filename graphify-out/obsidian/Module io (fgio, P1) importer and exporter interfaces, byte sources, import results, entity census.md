---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 100"
location: "L99"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Module io (fg::io, P1): importer and exporter interfaces, byte sources, import results, entity census

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | cache | `fg::cache` | spatial index interface and implementations | eval |

Open in VS Code: [docs/ARCHITECTURE.md:99](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:99)
<!-- context:end -->

## Connections
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [INFERRED]
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `references` [EXTRACTED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[importer.h]] - `implements` [INFERRED]
- [[source.h]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_100