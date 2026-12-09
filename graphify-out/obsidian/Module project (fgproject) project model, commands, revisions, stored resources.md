---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 108"
location: "L101"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_108
---

# Module project (fg::project): project model, commands, revisions, stored resources

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | import | step (new, P1) | `fg::step` | ISO 10303-21 parser, mapping of AP203, AP214 and AP242 entities to B-rep data, units, assembly tree | core, brep, io |

Open in VS Code: [docs/ARCHITECTURE.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:101)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_108