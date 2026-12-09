---
type: community
members: 44
---

# Community 168

**Members:** 44 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - concept - docs/refs/READING_LIST.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - concept - docs/ENVIRONMENT.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Jobs a 1080p frame, inspecting 1M points, building a 2563 brick cache; certified bounds double the work]] - concept - docs/interactives/w09-gpu-generations.html
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Step 4 GPU speed check at equal error bound]] - concept - docs/COST_PLAN.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - rationale - docs/ARCHITECTURE.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[toolsbuild.ps1]] - code - tools/build.ps1

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_168
SORT file.name ASC
```

## Connections to other communities
- 18 edges to [[_COMMUNITY_Community 2]]
- 14 edges to [[_COMMUNITY_Community 47]]
- 12 edges to [[_COMMUNITY_Community 133]]
- 11 edges to [[_COMMUNITY_Community 204]]
- 8 edges to [[_COMMUNITY_Community 5]]
- 6 edges to [[_COMMUNITY_Community 3]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 5 edges to [[_COMMUNITY_Community 67]]
- 4 edges to [[_COMMUNITY_Community 9]]
- 2 edges to [[_COMMUNITY_Community 109]]
- 1 edge to [[_COMMUNITY_Community 78]]
- 1 edge to [[_COMMUNITY_Community 169]]

## Top bridge nodes
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 5 communities
- [[docsENVIRONMENT]] - degree 15, connects to 5 communities
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - degree 16, connects to 3 communities
- [[The web application (section 13)]] - degree 7, connects to 3 communities