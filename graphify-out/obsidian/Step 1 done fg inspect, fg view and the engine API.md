---
source_file: "README.md"
type: "concept"
community: "Community 133"
location: "L88"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Step 1 done: fg inspect, fg view and the engine API

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Phase 1 build plan (current order)
> | Step | What it delivers | Status |
> |---|---|---|
> | **1. Finish P1, with a first view** | `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done |
> | **Gate S1** | Hard stop. The views and sample files are checked before step 2 starts | passed |
> | **2. P2 (slimmed), with slices** | `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices through the field. Added to it: the shape file, the feature layer and edges on B-spline curves | done ([[reportsP2\|report]]) |
> | **3. Finish the view** | Legend, layout, and speed on the largest file. Added to it: a shaded 3D surface for shape files, traced from the field and checked against it, that a slice cuts open | done ([[STEP3\|report]]) |
> | **4. GPU speed check** | GPU against CPU at equal error bound on an imported part's field | done ([[reportsSTEP4\|report]]) |
> | **5. The engine on the GPU** | Whole scenes, designs by their formula, simulations of a tool against part and fixture from Python, freeform faces | done ([[STEP5\|GPU]], formula (`docs/reports/FORMULA.md`), [[DESIGNS\|designed parts exact]], [[SIMULATE\|simulations]], freeform faces (`docs/reports/FREEFORM.md`)) |
> | **P4. The web viewer** | Open a STEP file in the browser, see it as a solid, probe it with a click, cut it open, compare an STL scan with it | built, being tested on real files ([[P4\|what it must do]], [[RUNBOOK\|how to start it]]) |
> | **Freeform faces on the GPU** | Near a freeform face the GPU gives the whole answer itself (distance, nearest face, side) and no longer asks the processor | trial passed, engine work in progress ([[FREEFORM_GPU\|plan and trial result]]) |

Open in VS Code: [README.md:248](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:248)
<!-- context:end -->

## Connections
- [[Engine_1]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[inspect()]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[view()]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133