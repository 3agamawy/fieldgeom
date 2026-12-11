---
type: community
members: 34
---

# Community 204

**Members:** 34 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[toolsbuild.ps1]] - code - tools/build.ps1

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_204
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Community 47]]
- 10 edges to [[_COMMUNITY_Community 168]]
- 10 edges to [[_COMMUNITY_Community 9]]
- 8 edges to [[_COMMUNITY_Community 2]]
- 7 edges to [[_COMMUNITY_Community 5]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 2 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 78]]
- 1 edge to [[_COMMUNITY_Community 80]]

## Top bridge nodes
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[docsENVIRONMENT]] - degree 15, connects to 6 communities
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - degree 12, connects to 4 communities
- [[The web application (section 13)]] - degree 7, connects to 3 communities
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - degree 5, connects to 3 communities