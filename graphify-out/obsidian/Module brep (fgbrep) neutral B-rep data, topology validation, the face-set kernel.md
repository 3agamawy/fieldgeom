---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Exchange-File Records"
location: "L90"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Module brep (fg::brep): neutral B-rep data, topology validation, the face-set kernel

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | brep (new) | `fg::brep` | neutral B-rep data, topology validation, the face-set kernel: closest point on trimmed faces, in-trim test, sign, face hierarchy | core, prim |

Open in VS Code: [docs/ARCHITECTURE.md:90](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:90)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Module prim (fgprim) one kernel per primitive]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `references` [EXTRACTED]
- [[brepcheck.h]] - `implements` [INFERRED]
- [[brepmodel.h]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records