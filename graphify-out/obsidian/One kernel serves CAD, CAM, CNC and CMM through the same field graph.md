---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L12"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# One kernel serves CAD, CAM, CNC and CMM through the same field graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> 1. WHAT WE ARE BUILDING
> A GPU-native, field-based geometry engine and, ultimately, a full CAD/CAM product built on it: a C++20 library with a GPU backend, Python bindings, a CLI, a benchmark harness, and an app. Geometry is represented as analytic/procedural signed distance fields, with a sparse adaptive structure as a derived cache. One kernel serves CAD, CAM, CNC and CMM: the same field graph that defines a design is w …
> The END GOAL is a CAD/CAM product for customers: design, toolpaths, simulation, drawings, inspection, and G-code for our own controllers. It is built last (Phase 4), but every earlier decision must keep it possible, and nothing in Phases 1 to 3 may have to be thrown away or redesigned for it.
> The FIRST DELIVERABLE (Phase 1): I upload a STEP model in the browser UI (the service runs locally in Phase 1), the engine processes it into its 3D signed-distance representation on the GPU, and I can see and probe the result and check that it is correct. Cutting and machining simulation start in Phase 2, after I approve Phase 1. The Phase 1 app is the first client of the product-grade engine API, …

Open in VS Code: [docs/PROJECT_BRIEF.md:12](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:12)
<!-- context:end -->

## Connections
- [[Field throughout view, machining and inspection all query the one field graph, which keeps face ids and the error bound]] - `semantically_similar_to` [INFERRED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]
- [[docsPROJECT_BRIEF]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity