---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L101"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Module project (fg::project): project model, commands, revisions, stored resources

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | feature (new, step 2c) | `fg::feature` | the state of every feature and the coverage of the surfaces, worked out from the field. The feature records themselves are in graph. Since Phase 1.5 also the round features of an imported part, read by the side the material is on (`recognise.h`, step #23), and their edits as field operations: a plug joined on and a cutter taken away (`edit.h`, st …

Open in VS Code: [docs/ARCHITECTURE.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:101)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3