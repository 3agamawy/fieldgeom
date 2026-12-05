---
source_file: "README.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L145"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# Phase 1 build plan in the current order (steps 1 to 4, Gate S1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Phase 1 build plan (current order)**
>
> Phase 1 delivers this: load a STEP model, convert it to the engine's distance-field
> representation, and see, probe and check the result. To show real results early and allow a stop
> at each step, it is being built in this order (details in
> [[docsCOST_PLAN|`docs/COST_PLAN.md`]]):
>
> | Step | What it delivers | Status |
> |---|---|---|
> | **1. Finish P1, with a first view** | `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done |
> | **Gate S1** | Hard stop. The views and sample files are checked before step 2 starts | the project is here |
> | **2. P2 (slimmed), with slices** | `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices coloured by distance and by face, then an error-bound heat map | not started |
> | **3. Finish the view** | Legend, layout, and speed on the largest file | |
> | **4. GPU speed check** | GPU against CPU at equal error bound on an imported part's field | |
>
> Deferred until these steps have been reviewed: the full web viewer (P4), freeform faces (P5),
> hardening on real files (P6), and the Python bindings.
>

Open in VS Code: [README.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:145)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `semantically_similar_to` [INFERRED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report