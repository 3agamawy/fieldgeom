---
source_file: "README.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L128"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# Design principles

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Design principles**
>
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

Open in VS Code: [README.md:128](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:128)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Every result carries an error bound]] - `references` [INFERRED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [INFERRED]
- [[README]] - `references` [EXTRACTED]
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - `references` [INFERRED]
- [[Sign convention negative inside (union = min)]] - `references` [INFERRED]
- [[Source of truth analytic composite fields]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity