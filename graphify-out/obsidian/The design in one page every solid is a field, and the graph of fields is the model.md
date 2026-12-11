---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L19"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# The design in one page: every solid is a field, and the graph of fields is the model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Everything else is derived from the graph and can be thrown away and rebuilt

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> A part imported from STEP, a shape built from primitives, a tool, a swept move and a piece of stock
> are all the same kind of object: a **field**, a function `f(p)` whose value is negative inside the
> solid and zero on its surface. Fields are built as a **graph** of leaves and operations. The graph
> is the model. Everything else is derived from it and can be thrown away and rebuilt.

Open in VS Code: [docs/ARCHITECTURE.md:26](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:26)
<!-- context:end -->

## Connections
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168