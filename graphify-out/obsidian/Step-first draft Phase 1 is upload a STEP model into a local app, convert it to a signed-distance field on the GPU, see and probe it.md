---
source_file: "docs/archive/PROJECT_BRIEF_v2_step_first_draft.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L13"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Step-first draft: Phase 1 is upload a STEP model into a local app, convert it to a signed-distance field on the GPU, see and probe it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[archivePROJECT_BRIEF_v2_step_first_draft|docs/archive/PROJECT_BRIEF_v2_step_first_draft.md]]
> 1. WHAT WE ARE BUILDING
> A GPU-native, field-based geometry engine and, ultimately, a full CAD/CAM product built on it: a C++20 library with a GPU backend, Python bindings, a CLI, a benchmark harness, and an app. Geometry is represented as analytic/procedural signed distance fields, with a sparse adaptive structure as a derived cache. One kernel serves CAD, CAM, CNC and CMM: the same field graph that defines a design is w …
> The END GOAL is a CAD/CAM product for customers: design, toolpaths, simulation, drawings, inspection, and G-code for our own controllers. It is built last (Phase 4), but every earlier decision must keep it possible, and nothing in Phases 1 to 3 may have to be thrown away or redesigned for it.
> The FIRST DELIVERABLE (Phase 1) is: I upload a STEP model into a local app, the engine processes it into its 3D signed-distance representation on the GPU, and I can see and probe the result and check that it is correct. Cutting and machining simulation start in Phase 2, after I approve Phase 1. The Phase 1 app is the first client of the product-grade engine API, not a throwaway.

Open in VS Code: [docs/archive/PROJECT_BRIEF_v2_step_first_draft.md:13](vscode://file/C:/Users/3agamawy/fieldgeom/docs/archive/PROJECT_BRIEF_v2_step_first_draft.md:13)
<!-- context:end -->

## Connections
- [[First deliverable upload a STEP model, convert it to a signed-distance model on the GPU, see and probe it]] - `semantically_similar_to` [INFERRED]
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan