---
source_file: "docs/archive/PROJECT_BRIEF_v1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L48"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# M1 was the closed-form cusp test, 0.6251 um

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]
> 5. MILESTONES (confirm pass criteria with me before each one starts)
> M0  Repo, build, test runner, benchmark harness.
> M1  Closed-form cusp test: 4 mm ball-end tool (R = 2 mm), 100 um pass spacing, parallel linear passes on a cube. Expected cusp height R - sqrt(R^2 - (s/2)^2) = 0.6251 um. Pass: measured value within the reported bound, and the bound is at most 50 nm (propose tighter if achievable). Also property tests: the lower-bound property is never violated against brute-force distances, and Booleans behave as …
> M2  Interval bounds and guaranteed culling with per-region expression simplification, plus the per-query status. Pass: results with culling are identical to results without on randomized scenes. Synthetic workload of at least 500,000 cutter locations with time and memory reported.
> M3  GPU port of distance sampling and culling. Also build a simple GPU voxel/dexel baseline and compare at EQUAL accuracy, not only against our CPU reference. Report speedups for both. Evaluate NanoVDB vs a custom hash-grid for the brick cache (ask me about license before adopting).
> M4  5-axis swept volumes behind the sweep interface. Implement inverted-trajectory tracing first. Evaluate or stub SVSDF (Wang 2024), spacetime continuation (Sellán 2021) and conservative depth-buffer sweeps (von Dziegielewski) as alternatives. Validate against a high-resolution brute-force reference. Collision only needs outside distance lower bounds.
> M5  Curve tracing as field intersection, then toolpaths. Validate first on 2.5D constant engagement and 3-axis scallop height against published baselines, then attempt 3D.
> M6  Accessibility and sequencing: C-space accessibility, compared against the PARC-style FFT convolution baseline.
> M7  CAD modeling layer: parametric graph editing and serialization, sketch profiles, blends/shell/patterns, mass properties with bounds, feature-preserving mesh extraction for display and STL export. Propose pass criteria after M3, using closed-form checks (for example volumes of sphere, box and torus within the reported bound, and a fillet radius check).
> KILL CRITERION: after M3, if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error, stop and report before continuing. Also report where it stands against the voxel/dexel GPU baseline.

Open in VS Code: [docs/archive/PROJECT_BRIEF_v1.md:48](vscode://file/C:/Users/3agamawy/fieldgeom/docs/archive/PROJECT_BRIEF_v1.md:48)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `semantically_similar_to` [INFERRED]
- [[Expected cusp height 0.6251 um for R = 2 mm and s = 100 um]] - `semantically_similar_to` [INFERRED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `semantically_similar_to` [INFERRED]
- [[archivePROJECT_BRIEF_v1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping