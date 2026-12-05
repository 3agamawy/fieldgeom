---
type: community
members: 26
---

# GPU Plan and Thesis Check

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 7
- [[refsREADING_LIST|docs/refs/READING_LIST.md]]: 5
- [[docsDECISIONS|docs/DECISIONS.md]]: 4
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 4
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]]: 1
- [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]]: 1
<!-- context:end -->

## Members
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - rationale - docs/PROJECT_BRIEF.md
- [[Equal accuracy needs a definition before the voxel baseline is built]] - concept - docs/refs/READING_LIST.md
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - concept - docs/PROJECT_BRIEF.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[Museth 2021 NanoVDB]] - paper - docs/refs/READING_LIST.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[Node.js and npm are not installed; needed for P4]] - concept - docs/ENVIRONMENT.md
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - concept - docs/DECISIONS.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - paper - docs/refs/READING_LIST.md
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - paper - docs/refs/READING_LIST.md
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - concept - docs/ARCHITECTURE.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U11 the three thesis-check definitions are settled before gate G1]] - rationale - docs/DECISIONS.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/GPU_Plan_and_Thesis_Check
SORT file.name ASC
```

## Connections to other communities
- 15 edges to [[_COMMUNITY_Reading List Papers]]
- 11 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 8 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 7 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 6 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 6 edges to [[_COMMUNITY_Explainer Pages]]
- 5 edges to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 3 edges to [[_COMMUNITY_Build Script and M0]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Modules and Layering]]
- 2 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Tooling Decisions]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Python Bindings Plan]]
- 1 edge to [[_COMMUNITY_Test Plan Rules]]

## Top bridge nodes
- [[P3 GPU evaluation]] - degree 18, connects to 8 communities
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - degree 11, connects to 7 communities
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - degree 16, connects to 6 communities
- [[docsENVIRONMENT]] - degree 14, connects to 6 communities
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - degree 7, connects to 4 communities