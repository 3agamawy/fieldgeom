---
source_file: "README.md"
type: "concept"
community: "Community 133"
location: "L103"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Step 1, done: reading and viewing STEP
> - **`fg inspect model.stp`** reads a STEP file (AP203, AP214 or AP242) and reports its units, its
>   parts and assembly tree, its faces and edges by kind, whether each solid is a closed shell,
>   bounding boxes in millimetres, the tolerance the file states beside the gaps actually measured,
>   and every entity that was not converted. `--json` gives the same report in a fixed layout.
> - **`fg view model.stp`** writes a self-contained HTML page: a 3D outline of the model's edges
>   beside that report, with picking and colouring by face, instance or curve kind. The page needs no
>   server and loads nothing from the network.
> - **The engine API** (`fg::api::Engine`) runs an import as a cancellable job with progress. `fg` is
>   a client of it, as every later UI will be.

Open in VS Code: [README.md:103](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:103)
<!-- context:end -->

## Connections
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_133