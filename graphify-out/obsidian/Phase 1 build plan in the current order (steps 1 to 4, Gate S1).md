---
source_file: "README.md"
type: "concept"
community: "Community 133"
location: "L145"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Phase 1 build plan in the current order (steps 1 to 4, Gate S1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Design principles
> - **Analytic fields are the source of truth.** Grids and bricks are caches.
> - **Every result carries an error bound.** Bounds and culling use interval arithmetic, not
>   sampling.
> - **CPU reference first.** A float64 CPU implementation comes first. The GPU must match it within
>   the stated bound.
> - **Our own STEP reader, read-only.** STEP files are parsed and converted to fields. There is no
>   B-rep modelling kernel.
> - **Persistent identity.** Every surface patch maps back to the face and assembly instance it came
>   from, and that identity survives edits.
> - **Engine and app are separate.** The engine exposes a versioned API (C++, Python and a service
>   interface). Every UI, including the first viewer, is a client of it. Long work runs as
>   cancellable jobs with progress.
> - **Conventions:** distances are negative inside (union = min). Lengths are in millimetres
>   internally. Results are deterministic.
>

Open in VS Code: [README.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:192)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `semantically_similar_to` [INFERRED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133