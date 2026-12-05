---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L71"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# C4: simple toolpath generators on the field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> PHASE 2 - cuts (starts only after I approve Phase 1)
> C1  The M1 cusp test and the sweep-specific M1 tests, exactly as in docs/specs/M1.md (rename it docs/specs/C1.md), with its proposed criteria (1 nm half-width target for the CPU reference, 50 nm kept for the FP32 GPU path, bit-identical results between MSVC and clang-cl), to be explained in plain language and confirmed with me before C1 starts. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 …
> C2  Guaranteed interval culling for tool sweeps. Pass: results with culling identical to without (value, gradient, patch id and status, bit for bit) on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported. Workload per your proposal: a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB R …
> C3  Cut playback, 3-axis and 3+2. Tool from a revolved profile (ball, flat, bull), stock, toolpath from the controller-neutral internal format (JSON or CSV) plus a reader for G0-G3 absolute-coordinate G-code only. Inverted-trajectory sweep behind the sweep interface. Timeline scrubbing, remaining stock vs the uploaded part as a deviation colour map, gouge and collision flags, engagement, and click …
> C4  Simple toolpath generators on the field: drop-cutter raster finishing and Z-level roughing (3-axis), viewable in C3.
> GATE G1 (after C4): thesis check. Before it, define with me the three things your C2 question raised: which CPU reference (an optimized multi-threaded float64 path, with the single-thread reference also reported), which hardware (this GTX 1080 and i7-8700K, and whether a newer card should also be sought), and what "equal error" means (largest certified surface deviation over the whole machined sur …

Open in VS Code: [docs/PROJECT_BRIEF.md:71](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:71)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[Hook C4 a strategy is a function registered by name that returns a toolpath]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Q2.3 Operations roughing, finishing, 3+2 and continuous 5-axis]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items