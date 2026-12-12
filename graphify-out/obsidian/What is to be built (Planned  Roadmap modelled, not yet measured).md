---
source_file: "docs/specs/C2.md"
type: "document"
community: "Community 84"
location: "L30"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What is to be built (Planned / Roadmap: modelled, not yet measured)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C2|docs/specs/C2.md]] › C2 specification: guaranteed interval culling for tool sweeps
> **What is to be built (Planned / Roadmap: modelled, not yet measured)**
>
> 1. **A spatial index of the moves**, behind the interface for spatial structures. A cell lists the
>    moves whose swept box can reach it, and the first move that may have cut there. A point asks
>    only the moves of its cell and of the cells its answer can reach.
> 2. **The float64 reference first.** With the index, the reference gives the bits of the run that
>    asks every move.
> 3. **The sweep on the GPU**, in float32 in a local frame, with a stated bound. Every GPU answer
>    lies within its stated bound of the reference, and the status is never stronger than the
>    reference's.
> 4. **The limits of #33 wired in.** A workload that does not fit the GPU's memory is tiled, a block
>    of moves or a region at a time, or falls back to the processor, and says so.
> 5. **The workload of the brief**, as a benchmark: at least 500,000 cutter locations, a raster
>    finishing pattern of a ball end over a smooth analytic surface on a block of 100 mm, designed
>    for 16 GB of memory. Time and memory are reported.
>

Open in VS Code: [docs/specs/C2.md:30](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C2.md:30)
<!-- context:end -->

## Connections
- [[C2 specification guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84