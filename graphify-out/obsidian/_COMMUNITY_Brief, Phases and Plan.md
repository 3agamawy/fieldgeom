---
type: community
members: 59
---

# Brief, Phases and Plan

**Members:** 59 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 21
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 6
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 6
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 4
- [[docsDECISIONS|docs/DECISIONS.md]]: 3
- [[specsM0|docs/specs/M0.md]]: 3
- [[build.ps1|tools/build.ps1]]: 3
- [[README|README.md]]: 2
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 2
- [[CLAUDE|CLAUDE.md]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[interactivesw01-stack.html|docs/interactives/w01-stack.html]]: 1
- [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]]: 1
- [[interactivesw09-gpu-generations.html|docs/interactives/w09-gpu-generations.html]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
- [[specsP2|docs/specs/P2.md]]: 1
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - concept - README.md
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - concept - docs/OPEN_QUESTIONS.md
- [[CLAUDE]] - document - CLAUDE.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - rationale - docs/interactives/w09-gpu-generations.html
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[End goal a CADCAM product for customers (design, toolpaths, simulation, drawings, inspection, G-code)]] - concept - docs/PROJECT_BRIEF.md
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - concept - docs/PROJECT_BRIEF.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[GATE 1 stop after P6 for the review of Phase 1]] - concept - docs/PROJECT_BRIEF.md
- [[Hook P3 nothing above the backend interface knows the GPU technology; cache builds are cancellable jobs]] - concept - docs/PRODUCT_ROADMAP.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Large models one mesh per part, coarse first and refined as jobs, binary transfer by content hash]] - concept - docs/ARCHITECTURE.md
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - concept - docs/specs/M0.md
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - concept - docs/specs/M0.md
- [[Milestones M0 to M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - concept - docs/PROJECT_BRIEF.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[Phase 1 STEP in, SDF engine, see it]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 2 cuts (only after Phase 1 is approved)]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 3 deeper engine]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 4 the CADCAM product, built last]] - concept - docs/PROJECT_BRIEF.md
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Platform a web application; the service runs locally in Phase 1]] - rationale - docs/PROJECT_BRIEF.md
- [[Reading list in priority A (read fully) and B (skim)]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Step-first draft Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[The web application (section 13)]] - concept - docs/ARCHITECTURE.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[U9 the platform is a web application]] - rationale - docs/DECISIONS.md
- [[Version 1 a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - concept - docs/ARCHITECTURE.md
- [[Where the GPU runs for customers is not decided]] - concept - docs/PROJECT_BRIEF.md
- [[archivePROJECT_BRIEF_v1]] - document - docs/archive/PROJECT_BRIEF_v1.md
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - document - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[build.ps1]] - code - tools/build.ps1
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsPROJECT_BRIEF]] - document - docs/PROJECT_BRIEF.md
- [[docsTASKS]] - document - docs/TASKS.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html
- [[specsM0]] - document - docs/specs/M0.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Brief_Phases_and_Plan
SORT file.name ASC
```

## Connections to other communities
- 20 edges to [[_COMMUNITY_Community 10]]
- 20 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 19 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 15 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 8 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 7 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 7 edges to [[_COMMUNITY_Reading List Papers]]
- 5 edges to [[_COMMUNITY_Explainer Pages]]
- 5 edges to [[_COMMUNITY_Community 88]]
- 5 edges to [[_COMMUNITY_Community 51]]
- 5 edges to [[_COMMUNITY_Community 121]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 3 edges to [[_COMMUNITY_Community 94]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Community 143]]
- 1 edge to [[_COMMUNITY_Community 57]]

## Top bridge nodes
- [[docsARCHITECTURE]] - degree 20, connects to 8 communities
- [[docsPROJECT_BRIEF]] - degree 18, connects to 8 communities
- [[CLAUDE]] - degree 15, connects to 5 communities
- [[Phase 1 STEP in, SDF engine, see it]] - degree 13, connects to 5 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 4 communities