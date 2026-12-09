---
source_file: "README.md"
type: "concept"
community: "Community 150"
location: "L110"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_150
---

# Where the imported solid goes next: the face-set leaf and its BVH (not built yet)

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
> What it did not do at the end of step 1: there was no distance field yet, and faces on B-spline
> surfaces were counted and reported but not converted. Step 2 below added the field.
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
> interactives show that design. Both were built in step 2.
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

Open in VS Code: [README.md:111](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:111)
<!-- context:end -->

## Connections
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[imgbvh.png]] - `references` [EXTRACTED]
- [[imgface-set.png]] - `references` [EXTRACTED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_150