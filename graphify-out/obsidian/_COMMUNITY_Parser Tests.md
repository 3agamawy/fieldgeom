---
type: community
members: 41
---

# Parser Tests

**Members:** 41 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 30
- [[cli_test.cpp|tests/cli_test.cpp]]: 20
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Q5.1 Inspection plan]] - concept - docs/PRODUCT_ROADMAP.md
- [[README]] - document - README.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[build.ps1]] - code - tools/build.ps1
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[fieldgeom a GPU-native, field-based geometry engine, and in the long run a CADCAM product]] - concept - README.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Parser_Tests
SORT file.name ASC
```

## Connections to other communities
- 17 edges to [[_COMMUNITY_Community 2]]
- 13 edges to [[_COMMUNITY_Community 17]]
- 13 edges to [[_COMMUNITY_Community 0]]
- 13 edges to [[_COMMUNITY_Explainer Pages]]
- 10 edges to [[_COMMUNITY_Community 5]]
- 9 edges to [[_COMMUNITY_Community 6]]
- 6 edges to [[_COMMUNITY_Community 18]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 3 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]

## Top bridge nodes
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 7 communities
- [[P3 GPU evaluation]] - degree 18, connects to 6 communities
- [[README]] - degree 11, connects to 6 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 5 communities
- [[docsENVIRONMENT]] - degree 14, connects to 5 communities