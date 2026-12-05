---
type: community
members: 38
---

# Brief, Phases and Plan

**Members:** 38 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 19
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 5
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 5
- [[README|README.md]]: 2
- [[CLAUDE|CLAUDE.md]]: 1
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[interactivesw01-stack.html|docs/interactives/w01-stack.html]]: 1
- [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]]: 1
<!-- context:end -->

## Members
- [[3D-native, no 2D slicing]] - rationale - docs/PROJECT_BRIEF.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[ADF  brick cache (sparse adaptive structure, derived)]] - concept - docs/PROJECT_BRIEF.md
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - concept - README.md
- [[Ask the user for three real files prismatic, with fillets and chamfers, with freeform surfaces]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[CLAUDE]] - document - CLAUDE.md
- [[Decisions already made (brief section 2)]] - concept - docs/PROJECT_BRIEF.md
- [[Design principles]] - concept - README.md
- [[End goal a CADCAM product for customers (design, toolpaths, simulation, drawings, inspection, G-code)]] - concept - docs/PROJECT_BRIEF.md
- [[Explain in plain language before asking for a confirmation]] - rationale - docs/PROJECT_BRIEF.md
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - concept - docs/PROJECT_BRIEF.md
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - rationale - docs/interactives/w08-brep-vs-field.html
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[Keep DECISIONS, OPEN_QUESTIONS and TASKS current]] - rationale - docs/PROJECT_BRIEF.md
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Phase 1 STEP in, SDF engine, see it]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 2 cuts (only after Phase 1 is approved)]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 3 deeper engine]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 4 the CADCAM product, built last]] - concept - docs/PROJECT_BRIEF.md
- [[Plan first; ask about forks that are expensive to undo]] - rationale - docs/PROJECT_BRIEF.md
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Reading list in priority A (read fully) and B (skim)]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Reading split by phase Phase 1 papers read now, the rest when their phase begins]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[STEP reading is our own and read-only parse STEP and convert it to fields]] - rationale - docs/PROJECT_BRIEF.md
- [[STEP, DWG, PDF and STL import were out of scope]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Sign convention negative inside (union = min)]] - rationale - docs/PROJECT_BRIEF.md
- [[Small commits, one concern each]] - rationale - docs/PROJECT_BRIEF.md
- [[Source of truth analytic composite fields]] - rationale - docs/PROJECT_BRIEF.md
- [[Step-first draft Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[Version 1 a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Working agreements (brief section 8)]] - concept - docs/PROJECT_BRIEF.md
- [[archivePROJECT_BRIEF_v1]] - document - docs/archive/PROJECT_BRIEF_v1.md
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - document - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsPROJECT_BRIEF]] - document - docs/PROJECT_BRIEF.md
- [[docsTASKS]] - document - docs/TASKS.md
- [[fieldgeom column STEP read-only and STL, faces become field leaves, an analytic field graph, batch f(p) with distance, face id and bound, Booleans are min and max, a GPU brick cache with a ce_f3cefd06]] - concept - docs/interactives/w01-stack.html

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Brief_Phases_and_Plan
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 12 edges to [[_COMMUNITY_Community 10]]
- 12 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 11 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 9 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 7 edges to [[_COMMUNITY_Reading List Papers]]
- 6 edges to [[_COMMUNITY_Community 18]]
- 6 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 5 edges to [[_COMMUNITY_Community 121]]
- 4 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Community 124]]
- 4 edges to [[_COMMUNITY_Community 51]]
- 3 edges to [[_COMMUNITY_Build Script and M0]]
- 3 edges to [[_COMMUNITY_Community 94]]
- 3 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[docsARCHITECTURE]] - degree 20, connects to 9 communities
- [[docsPROJECT_BRIEF]] - degree 18, connects to 7 communities
- [[Phase 1 STEP in, SDF engine, see it]] - degree 13, connects to 7 communities
- [[Decisions already made (brief section 2)]] - degree 15, connects to 5 communities
- [[CLAUDE]] - degree 15, connects to 5 communities