---
source_file: "docs/reports/P2.md"
type: "document"
community: "Expected Edge Data"
location: "L124"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# What exists

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2b: fields without STEP, the shape file
> **What exists**
>
> - **The shape file** (`include/fieldgeom/graph/shape.h`): the field graph as JSON in one fixed
>   form. Two examples are stored under `tests/data/shape/`: a 40 x 30 x 12 block with a 10 mm hole
>   (376 bytes, three nodes and one named parameter) and one node of every kind (1,187 bytes).
> - **Our own JSON reader** (`core/json_value`): strict, with the line and column of what it refuses.
> - **Loading** (`fg::api::Engine::load`): a shape file is loaded by the same call as a STEP file.
> - **`fg probe`** on a shape file names the node whose surface is nearest, by kind and name.
> - **`fg view`** on a shape file shows the slices. There are no edges to draw, so the page frames
>   the slices, and the read-out under the pointer names the node.
>

Open in VS Code: [docs/reports/P2.md:124](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:124)
<!-- context:end -->

## Connections
- [[Part 2b fields without STEP, the shape file]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Expected_Edge_Data