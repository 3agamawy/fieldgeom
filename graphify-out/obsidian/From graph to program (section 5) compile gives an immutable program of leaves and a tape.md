---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L540"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# From graph to program (section 5): compile gives an immutable program of leaves and a tape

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

Open in VS Code: [docs/ARCHITECTURE.md:36](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:36)
<!-- context:end -->

## Connections
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - `references` [EXTRACTED]
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [INFERRED]
- [[One interface for every leaf leaf_eval and leaf_range]] - `references` [EXTRACTED]
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - `references` [EXTRACTED]
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping