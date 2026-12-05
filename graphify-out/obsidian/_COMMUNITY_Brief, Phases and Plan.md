---
type: community
members: 43
---

# Brief, Phases and Plan

**Members:** 43 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 16
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 9
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 5
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 4
- [[README|README.md]]: 2
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 2
- [[CLAUDE|CLAUDE.md]]: 1
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[interactivesw01-stack.html|docs/interactives/w01-stack.html]]: 1
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A design made in Q1 cannot be exported as STEP]] - concept - docs/PRODUCT_ROADMAP.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - concept - README.md
- [[C2 no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath]] - concept - docs/OPEN_QUESTIONS.md
- [[CLAUDE]] - document - CLAUDE.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[End goal a CADCAM product for customers (design, toolpaths, simulation, drawings, inspection, G-code)]] - concept - docs/PROJECT_BRIEF.md
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - concept - docs/PROJECT_BRIEF.md
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Local edits of imported geometry are not available]] - concept - docs/PRODUCT_ROADMAP.md
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - rationale - docs/PROJECT_BRIEF.md
- [[Not decided and not needed before Phase 4 constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing]] - concept - docs/PRODUCT_ROADMAP.md
- [[Not planned at all STEP export, B-rep operations, a B-rep kernel, force and wear physics, compensation, firmware]] - concept - docs/PROJECT_BRIEF.md
- [[Order of Q1 to Q5 a machining-first order would reach G-code sooner; the user chooses]] - concept - docs/PRODUCT_ROADMAP.md
- [[Phase 1 STEP in, SDF engine, see it]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 2 cuts (only after Phase 1 is approved)]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 3 deeper engine]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 4 the CADCAM product, built last]] - concept - docs/PROJECT_BRIEF.md
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Q1.2 Sketcher (needs a 2D constraint solver, the largest new component in Q1)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1.4 Assemblies parts placed by transforms, then by mates]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1.5 Imported parts as a base feature]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1 CAD application]] - concept - docs/PROJECT_BRIEF.md
- [[Reading list in priority A (read fully) and B (skim)]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Reading split by phase Phase 1 papers read now, the rest when their phase begins]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Roadmap status a proposal, plan only; nothing in Phase 4 is built before approval]] - concept - docs/PRODUCT_ROADMAP.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Step-first draft Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[Version 1 a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[archivePROJECT_BRIEF_v1]] - document - docs/archive/PROJECT_BRIEF_v1.md
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - document - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsPRODUCT_ROADMAP]] - document - docs/PRODUCT_ROADMAP.md
- [[docsPROJECT_BRIEF]] - document - docs/PROJECT_BRIEF.md
- [[docsTASKS]] - document - docs/TASKS.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Brief_Phases_and_Plan
SORT file.name ASC
```

## Connections to other communities
- 16 edges to [[_COMMUNITY_Open Questions and Later Items]]
- 16 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 16 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 13 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 9 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 6 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 6 edges to [[_COMMUNITY_Reading List Papers]]
- 5 edges to [[_COMMUNITY_P1 Work Items]]
- 4 edges to [[_COMMUNITY_Build Script and M0]]
- 4 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 4 edges to [[_COMMUNITY_Cost Plan and README]]
- 2 edges to [[_COMMUNITY_Working Agreements]]
- 2 edges to [[_COMMUNITY_Modules and Layering]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]

## Top bridge nodes
- [[docsARCHITECTURE]] - degree 20, connects to 8 communities
- [[docsPROJECT_BRIEF]] - degree 18, connects to 7 communities
- [[CLAUDE]] - degree 15, connects to 6 communities
- [[Phase 1 STEP in, SDF engine, see it]] - degree 13, connects to 6 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 5 communities