---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L72"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# GATE G1: thesis check, the GPU engine about 10x the CPU reference at equal error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> PHASE 2 - cuts (starts only after I approve Phase 1)
> C1  The M1 cusp test and the sweep-specific M1 tests, exactly as in docs/specs/M1.md (rename it docs/specs/C1.md), with its proposed criteria (1 nm half-width target for the CPU reference, 50 nm kept for the FP32 GPU path, bit-identical results between MSVC and clang-cl), to be explained in plain language and confirmed with me before C1 starts. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 …
> C2  Guaranteed interval culling for tool sweeps. Pass: results with culling identical to without (value, gradient, patch id and status, bit for bit) on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported. Workload per your proposal: a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB R …
> C3  Cut playback, 3-axis and 3+2. Tool from a revolved profile (ball, flat, bull), stock, toolpath from the controller-neutral internal format (JSON or CSV) plus a reader for G0-G3 absolute-coordinate G-code only. Inverted-trajectory sweep behind the sweep interface. Timeline scrubbing, remaining stock vs the uploaded part as a deviation colour map, gouge and collision flags, engagement, and click …
> C4  Simple toolpath generators on the field: drop-cutter raster finishing and Z-level roughing (3-axis), viewable in C3.
> GATE G1 (after C4): thesis check. Before it, define with me the three things your C2 question raised: which CPU reference (an optimized multi-threaded float64 path, with the single-thread reference also reported), which hardware (this GTX 1080 and i7-8700K, and whether a newer card should also be sought), and what "equal error" means (largest certified surface deviation over the whole machined sur …

Open in VS Code: [docs/PROJECT_BRIEF.md:72](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:72)

Groups it belongs to:

- The voxel and sampled-field baselines that gate G1 compares against: with [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]], [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]], [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]], [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]]
<!-- context:end -->

## Connections
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [EXTRACTED]
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [EXTRACTED]
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [EXTRACTED]
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - `references` [EXTRACTED]
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - `references` [INFERRED]
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - `conceptually_related_to` [INFERRED]
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `conceptually_related_to` [EXTRACTED]
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - `conceptually_related_to` [INFERRED]
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - `semantically_similar_to` [INFERRED]
- [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]] - `conceptually_related_to` [EXTRACTED]
- [[Kurfess et al. Converting Multi-Axis Machine Tools into Subtractive 3D Printers (slide deck, not retrieved)]] - `conceptually_related_to` [EXTRACTED]
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `conceptually_related_to` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check