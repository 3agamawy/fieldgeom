---
type: community
members: 52
---

# Community 293

**Members:** 52 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - concept - docs/OPEN_QUESTIONS.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[Decisions made by the user (U1 to U17)]] - concept - docs/DECISIONS.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[GPU figures from AMD (RX 9070 XT), TechPowerUp (RTX 5090) and the NVIDIA H200 datasheet; all illustrative until step 4 measures them]] - rationale - docs/interactives/index.html
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[Node.js and npm are not installed; needed for P4]] - concept - docs/ENVIRONMENT.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - concept - docs/DECISIONS.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - concept - docs/ARCHITECTURE.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[toolsbuild.ps1]] - code - tools/build.ps1

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_293
SORT file.name ASC
```

## Connections to other communities
- 31 edges to [[_COMMUNITY_Community 2]]
- 19 edges to [[_COMMUNITY_Community 204]]
- 13 edges to [[_COMMUNITY_Community 133]]
- 10 edges to [[_COMMUNITY_Community 168]]
- 10 edges to [[_COMMUNITY_Community 5]]
- 8 edges to [[_COMMUNITY_Community 47]]
- 8 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 16]]
- 4 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 67]]
- 2 edges to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 150]]
- 1 edge to [[_COMMUNITY_Community 200]]
- 1 edge to [[_COMMUNITY_Community 87]]

## Top bridge nodes
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 7 communities
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[Technical requirements (brief section 3)]] - degree 8, connects to 6 communities
- [[docsENVIRONMENT]] - degree 15, connects to 5 communities
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 4 communities