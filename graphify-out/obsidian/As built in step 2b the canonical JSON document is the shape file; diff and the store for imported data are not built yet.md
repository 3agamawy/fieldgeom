---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 232"
location: "L1404"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_232
---

# As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> *As built in step 2b* (`graph/shape.h`, `DECISIONS.md` H1 to H10): the document is the shape file,
> `"fieldgeom_shape": 1`, with the root node and the units beside the tables. `graph::to_json` writes
> it and `graph::from_json` reads it strictly. `Engine::load` accepts it beside STEP and tells it by
> its content, so `fg probe` and `fg view` take either. Not built yet: `diff`, and the store for
> imported data (a file that names an imported solid loads without a field and says so).

Open in VS Code: [docs/ARCHITECTURE.md:1497](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1497)
<!-- context:end -->

## Connections
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[Shape]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_232