---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 9"
location: "L1285"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_9
---

# Where customer CAD files are stored: in Phase 1 nothing leaves the machine; loopback only, with a random token

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.2 Jobs
> Since step 5 (interface 0.4.0) an engine made with `EngineConfig::gpu` answers on the GPU where the
> caller allows an error (`EvalOptions::within_mm` above 0) and the field is solids in their places.
> Everything else, and every point the GPU leaves open, goes to the reference. `EvalJob::gpu()` and
> `SurfaceJob::gpu()` return a `GpuUse`: whether the GPU was used, why not, and how many points it
> left to the reference, counted by reason (`GpuUse::left_by`). The bricks of every open scene share
> one budget on the GPU (`EngineConfig::gpu_memory`, learnt at the start when not given): a scene
> takes what is left less a quarter of the whole, what does not fit goes in parts of space or to the
> reference, which then says how much it would need, and `Engine::forget` gives a scene's share back
> (decision G52). Simulations of a tool (`brep::score`, `gpu::score`) are not behind this
> facade yet (`OPEN_QUESTIONS.md`, B15).

Open in VS Code: [docs/ARCHITECTURE.md:1285](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1285)
<!-- context:end -->

## Connections
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_9