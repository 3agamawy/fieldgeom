---
type: community
members: 15
---

# Community 242

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_242
SORT file.name ASC
```

## Connections to other communities
- 9 edges to [[_COMMUNITY_Community 2]]
- 8 edges to [[_COMMUNITY_Community 3]]
- 6 edges to [[_COMMUNITY_Community 16]]
- 6 edges to [[_COMMUNITY_Community 5]]
- 6 edges to [[_COMMUNITY_Community 47]]
- 5 edges to [[_COMMUNITY_Community 133]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 43]]

## Top bridge nodes
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[docsENVIRONMENT]] - degree 14, connects to 5 communities
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - degree 12, connects to 5 communities
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - degree 6, connects to 2 communities
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - degree 5, connects to 2 communities