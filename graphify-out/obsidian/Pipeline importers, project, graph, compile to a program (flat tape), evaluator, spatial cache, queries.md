---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L26"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Pipeline: importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> ```
>  browser UI          Python           CLI               clients: no geometry code of their own
>      | HTTP             | in-process     | in-process
>  +---v-----+            |                |
>  | service |            |                |
>  +---+-----+            |                |
>  +---v------------------v----------------v---+
>  |  engine API: projects, commands, jobs     |          one versioned facade (section 12)
>  +---+---------------------------------------+
>      |
>  importers --> project --> graph --compile--> program --> evaluator (CPU float64 reference, later CUDA)
>  (STEP, STL)               (the model)        (flat tape)      |
>                                                                +-- spatial cache (what matters where)
>                                                                +-- queries (probe, closest point, casts,
>                                                                    slices, mesh, mass properties)
> ```

Open in VS Code: [docs/ARCHITECTURE.md:26](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:26)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [INFERRED]
- [[The design in one page every solid is a field, and the graph of fields is the model]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping