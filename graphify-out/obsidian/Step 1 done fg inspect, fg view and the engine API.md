---
source_file: "README.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L88"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# Step 1 done: fg inspect, fg view and the engine API

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Step 1, done: reading and viewing STEP**
>
> - **`fg inspect model.stp`** reads a STEP file (AP203, AP214 or AP242) and reports its units, its
>   parts and assembly tree, its faces and edges by kind, whether each solid is a closed shell,
>   bounding boxes in millimetres, the tolerance the file states beside the gaps actually measured,
>   and every entity that was not converted. `--json` gives the same report in a fixed layout.
> - **`fg view model.stp`** writes a self-contained HTML page: a 3D outline of the model's edges
>   beside that report, with picking and colouring by face, instance or curve kind. The page needs no
>   server and loads nothing from the network.
> - **The engine API** (`fg::api::Engine`) runs an import as a cancellable job with progress. `fg` is
>   a client of it, as every later UI will be.
>
> What it does not do yet: there is no distance field, faces on B-spline surfaces are counted and
> reported but not converted, and no independent reader has cross-checked the results.
>
> Measured in December 2026, with details in [[reportsP1|`docs/reports/P1.md`]]: 184 tests
> pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
> files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
> closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
> tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
> because they lie on a B-spline surface or have a B-spline edge.
>
> **Where the imported solid goes next: the face-set leaf and its BVH**
>
> Step 1 reads a solid as exact faces. Step 2 turns that solid into one building block of the field,
> the face-set leaf, and searches its faces through a bounding volume hierarchy (BVH). The two
> interactives show that design. Neither is built yet.
>
> [[imgface-set.png|![A probe point measured against the five faces of a plate with a hole]]](https://3agamawy.github.io/fieldgeom/interactives/#face-set)
>
> **The face-set leaf.** To answer one query the leaf measures the distance to every face, keeps the
> closest, and reads inside or outside from the normal at the closest point. The answer names the
> face it came from.
>
> [[imgbvh.png|![Nested boxes around the faces, with the boxes a query skips]]](https://3agamawy.github.io/fieldgeom/interactives/#bvh)
>
> **The BVH.** The faces are grouped into nested boxes. A query skips every box that is farther away
> than the closest face found so far, so it measures a handful of faces and still returns exactly
> the same answer.
>

Open in VS Code: [README.md:88](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:88)
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[inspect()]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[view()]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report