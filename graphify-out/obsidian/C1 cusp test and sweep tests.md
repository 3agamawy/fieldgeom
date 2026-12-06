---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L68"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# C1: cusp test and sweep tests

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> PHASE 2 - cuts (starts only after I approve Phase 1)
> C1  The M1 cusp test and the sweep-specific M1 tests, exactly as in docs/specs/M1.md (rename it docs/specs/C1.md), with its proposed criteria (1 nm half-width target for the CPU reference, 50 nm kept for the FP32 GPU path, bit-identical results between MSVC and clang-cl), to be explained in plain language and confirmed with me before C1 starts. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 …
> C2  Guaranteed interval culling for tool sweeps. Pass: results with culling identical to without (value, gradient, patch id and status, bit for bit) on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported. Workload per your proposal: a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB R …
> C3  Cut playback, 3-axis and 3+2. Tool from a revolved profile (ball, flat, bull), stock, toolpath from the controller-neutral internal format (JSON or CSV) plus a reader for G0-G3 absolute-coordinate G-code only. Inverted-trajectory sweep behind the sweep interface. Timeline scrubbing, remaining stock vs the uploaded part as a deviation colour map, gouge and collision flags, engagement, and click …
> C4  Simple toolpath generators on the field: drop-cutter raster finishing and Z-level roughing (3-axis), viewable in C3.
> GATE G1 (after C4): thesis check. Before it, define with me the three things your C2 question raised: which CPU reference (an optimized multi-threaded float64 path, with the single-thread reference also reported), which hardware (this GTX 1080 and i7-8700K, and whether a newer card should also be sought), and what "equal error" means (largest certified surface deviation over the whole machined sur …

Open in VS Code: [docs/PROJECT_BRIEF.md:68](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:68)
<!-- context:end -->

## Connections
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - `references` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `references` [EXTRACTED]
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - `references` [EXTRACTED]
- [[M1 was the closed-form cusp test, 0.6251 um]] - `semantically_similar_to` [INFERRED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `references` [EXTRACTED]
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - `references` [EXTRACTED]
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping