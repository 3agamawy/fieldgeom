---
type: community
members: 54
---

# Brief, Phases and Plan

**Members:** 54 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 16
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 8
- [[README|README.md]]: 6
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 5
- [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]: 4
- [[specsM0|docs/specs/M0.md]]: 3
- [[build.ps1|tools/build.ps1]]: 3
- [[docsDECISIONS|docs/DECISIONS.md]]: 2
- [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]]: 2
- [[CLAUDE|CLAUDE.md]]: 1
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[A design made in Q1 cannot be exported as STEP]] - concept - docs/PRODUCT_ROADMAP.md
- [[A4 what the user's approved covers]] - concept - docs/OPEN_QUESTIONS.md
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - concept - README.md
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C2 no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath]] - concept - docs/OPEN_QUESTIONS.md
- [[CLAUDE]] - document - CLAUDE.md
- [[End goal a CADCAM product for customers (design, toolpaths, simulation, drawings, inspection, G-code)]] - concept - docs/PROJECT_BRIEF.md
- [[Explain in plain language before asking for a confirmation]] - rationale - docs/PROJECT_BRIEF.md
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - concept - docs/PROJECT_BRIEF.md
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - concept - docs/PROJECT_BRIEF.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[Keep DECISIONS, OPEN_QUESTIONS and TASKS current]] - rationale - docs/PROJECT_BRIEF.md
- [[Kill criterion after M3 stop if the GPU engine with certified bounds is not roughly 10x faster than the CPU reference at equal error]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Local edits of imported geometry are not available]] - concept - docs/PRODUCT_ROADMAP.md
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - concept - docs/specs/M0.md
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - concept - docs/specs/M0.md
- [[Milestones M0 to M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Not decided and not needed before Phase 4 constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing]] - concept - docs/PRODUCT_ROADMAP.md
- [[Not planned at all STEP export, B-rep operations, a B-rep kernel, force and wear physics, compensation, firmware]] - concept - docs/PROJECT_BRIEF.md
- [[Order of Q1 to Q5 a machining-first order would reach G-code sooner; the user chooses]] - concept - docs/PRODUCT_ROADMAP.md
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - concept - docs/PROJECT_BRIEF.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[Phase 1 STEP in, SDF engine, see it]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 2 cuts (only after Phase 1 is approved)]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 3 deeper engine]] - concept - docs/PROJECT_BRIEF.md
- [[Phase 4 the CADCAM product, built last]] - concept - docs/PROJECT_BRIEF.md
- [[Plan first; ask about forks that are expensive to undo]] - rationale - docs/PROJECT_BRIEF.md
- [[Plan Phase 1 (P0 to P6, GATE 1), Phase 2 (C1 to C4, GATE G1), Phase 3 (M4 to M7), Phase 4 (Q1 to Q5)]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Q1.2 Sketcher (needs a 2D constraint solver, the largest new component in Q1)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1.4 Assemblies parts placed by transforms, then by mates]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q1 CAD application]] - concept - docs/PROJECT_BRIEF.md
- [[README]] - document - README.md
- [[Reading list in priority A (read fully) and B (skim)]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Reading split by phase Phase 1 papers read now, the rest when their phase begins]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[Roadmap status a proposal, plan only; nothing in Phase 4 is built before approval]] - concept - docs/PRODUCT_ROADMAP.md
- [[Small commits, one concern each]] - rationale - docs/PROJECT_BRIEF.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[Step-first draft Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - rationale - docs/DECISIONS.md
- [[Version 1 a field-based engine proved first on manufacturing simulation; CAD modelling after M3 as M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Working agreements (brief section 8)]] - concept - docs/PROJECT_BRIEF.md
- [[archivePROJECT_BRIEF_v1]] - document - docs/archive/PROJECT_BRIEF_v1.md
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - document - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[build.ps1]] - code - tools/build.ps1
- [[docsARCHITECTURE]] - document - docs/ARCHITECTURE.md
- [[docsPRODUCT_ROADMAP]] - document - docs/PRODUCT_ROADMAP.md
- [[docsPROJECT_BRIEF]] - document - docs/PROJECT_BRIEF.md
- [[docsTASKS]] - document - docs/TASKS.md
- [[fieldgeom a GPU-native, field-based geometry engine, and in the long run a CADCAM product]] - concept - README.md
- [[specsM0]] - document - docs/specs/M0.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Brief_Phases_and_Plan
SORT file.name ASC
```

## Connections to other communities
- 19 edges to [[_COMMUNITY_Reading List Papers]]
- 18 edges to [[_COMMUNITY_Community 33]]
- 11 edges to [[_COMMUNITY_Community 7]]
- 10 edges to [[_COMMUNITY_Community 10]]
- 10 edges to [[_COMMUNITY_Community 2]]
- 8 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 7 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 6 edges to [[_COMMUNITY_Community 51]]
- 4 edges to [[_COMMUNITY_Explainer Pages]]
- 3 edges to [[_COMMUNITY_Web Stack Licences]]
- 3 edges to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Community 13]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 143]]
- 1 edge to [[_COMMUNITY_Community 57]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]

## Top bridge nodes
- [[docsARCHITECTURE]] - degree 20, connects to 6 communities
- [[docsPROJECT_BRIEF]] - degree 18, connects to 6 communities
- [[README]] - degree 11, connects to 5 communities
- [[CLAUDE]] - degree 15, connects to 4 communities
- [[Phase 1 STEP in, SDF engine, see it]] - degree 13, connects to 4 communities