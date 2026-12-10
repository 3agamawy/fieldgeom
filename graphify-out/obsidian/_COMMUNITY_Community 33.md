---
type: community
members: 62
---

# Community 33

**Members:** 62 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[CLAUDE]] - document - CLAUDE.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - concept - docs/ARCHITECTURE.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - concept - docs/ARCHITECTURE.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Hook P2 every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - rationale - docs/ARCHITECTURE.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - rationale - docs/PROJECT_BRIEF.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[toolsbuild.ps1]] - code - tools/build.ps1

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_33
SORT file.name ASC
```

## Connections to other communities
- 24 edges to [[_COMMUNITY_Community 2]]
- 24 edges to [[_COMMUNITY_Community 204]]
- 17 edges to [[_COMMUNITY_Community 3]]
- 14 edges to [[_COMMUNITY_Community 47]]
- 13 edges to [[_COMMUNITY_Community 5]]
- 13 edges to [[_COMMUNITY_Community 9]]
- 7 edges to [[_COMMUNITY_Community 168]]
- 6 edges to [[_COMMUNITY_Community 36]]
- 5 edges to [[_COMMUNITY_Community 16]]
- 5 edges to [[_COMMUNITY_Community 173]]
- 4 edges to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 38]]
- 1 edge to [[_COMMUNITY_Community 78]]

## Top bridge nodes
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - degree 19, connects to 7 communities
- [[P3 GPU evaluation]] - degree 18, connects to 7 communities
- [[docsARCHITECTURE]] - degree 21, connects to 6 communities
- [[docsENVIRONMENT]] - degree 15, connects to 6 communities
- [[CLAUDE]] - degree 15, connects to 5 communities