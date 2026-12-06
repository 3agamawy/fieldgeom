---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L19"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# The design in one page: every solid is a field, and the graph of fields is the model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Everything else is derived from the graph and can be thrown away and rebuilt

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **1. The design in one page**
>
> A part imported from STEP, a shape built from primitives, a tool, a swept move and a piece of stock
> are all the same kind of object: a **field**, a function `f(p)` whose value is negative inside the
> solid and zero on its surface. Fields are built as a **graph** of leaves and operations. The graph
> is the model. Everything else is derived from it and can be thrown away and rebuilt.
>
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
>
> The positions that need your approval, each explained in the section named.
>
> Kept from the first version, which you have not approved yet either:
>
> 1. **Distance quality is tracked per side.** Each node declares, separately for outside and inside,
>    whether its value is the EXACT distance, a LOWER BOUND on it, or UNKNOWN (section 3.2).
> 2. **A result is upgraded from "bound-only" to "certified" by a witness check**, and only then
>    (section 6.2).
> 3. **The tape is made of whole leaves, not arithmetic.** One instruction evaluates one primitive,
>    one imported solid or one sweep, so identity, closest points and tight ranges stay attached
>    (section 5).
> 4. **Culling is value-preserving.** Something is dropped from a region only when bounds prove it
>    can never be the winner there, so results with and without the cache are identical
>    (sections 4.7 and 7.2).
> 5. **The CPU reference evaluates enclosures.** Every value is computed with outward-rounded
>    interval arithmetic, so the error bound it reports is rigorous (section 6.4).
> 6. **Identity is a triple** (node, face, instance) built from ids that are never reused
>    (section 9).
> 7. **Three things sit behind interfaces from the start**: the spatial structure, the sweep method
>    and the compute backend (sections 7, 8, 11).
>
> New in this version:
>
> 8. **An imported solid is one leaf, a "face set".** Its value is the exact distance to the nearest
>    point of its faces, found directly on the trimmed analytic surfaces. It is not converted to a
>    Boolean expression and not tessellated (section 4).
> 9. **The sign comes from the nearest face, edge or vertex**, using the topology that STEP states
>    explicitly. A second, independent method checks it in the tests and takes over at the few
>    features where the first cannot decide (section 4.4).
> 10. **The tolerance of the file is measured on import and is part of every error bound**
>     (section 4.5).
> 11. **A face the engine cannot evaluate exactly yet is kept as a "bound-only" face. Nothing is
>     dropped.** Results that could depend on such a face say so (section 4.6).
> 12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
>     is a command, and undo is a walk back through immutable revisions (section 12).
> 13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
>
> *… 4 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:19](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:19)
<!-- context:end -->

## Connections
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping