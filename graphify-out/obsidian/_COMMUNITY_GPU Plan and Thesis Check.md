---
type: community
members: 44
---

# GPU Plan and Thesis Check

**Members:** 44 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 14
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 7
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 6
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 5
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 5
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 1
- [[interactivesw04-bvh.html|docs/interactives/w04-bvh.html]]: 1
- [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]]: 1
- [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
<!-- context:end -->

## Members
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - paper - docs/refs/READING_LIST.md
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[Decisions made by the user (U1 to U17)]] - concept - docs/DECISIONS.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Equal accuracy needs a definition before the voxel baseline is built]] - concept - docs/refs/READING_LIST.md
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[Museth 2021 NanoVDB]] - paper - docs/refs/READING_LIST.md
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - concept - docs/DECISIONS.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Question for the user parametric feature history, API-first, or both]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - concept - docs/ARCHITECTURE.md
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - paper - docs/refs/READING_LIST.md
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - concept - docs/ARCHITECTURE.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U11 the three thesis-check definitions are settled before gate G1]] - rationale - docs/DECISIONS.md
- [[U13 the project's own code has no licence yet]] - rationale - docs/DECISIONS.md
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - rationale - docs/DECISIONS.md
- [[U2 the names fieldgeom and fg are kept]] - rationale - docs/DECISIONS.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - rationale - docs/DECISIONS.md
- [[U8 named parameters only; expressions in M7; angles in radians]] - rationale - docs/DECISIONS.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/GPU_Plan_and_Thesis_Check
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Reading List Papers]]
- 17 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 11 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 9 edges to [[_COMMUNITY_Community 10]]
- 9 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 8 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Community 51]]
- 3 edges to [[_COMMUNITY_Community 124]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 3 edges to [[_COMMUNITY_Web Stack Licences]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Build Script and M0]]
- 2 edges to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]

## Top bridge nodes
- [[Decisions made by the user (U1 to U17)]] - degree 18, connects to 8 communities
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[docsENVIRONMENT]] - degree 14, connects to 6 communities
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - degree 11, connects to 5 communities
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - degree 16, connects to 4 communities