---
source_file: "docs/reports/VIEWER_FIXES.md"
type: "document"
community: "Community 348"
location: "L113"
tags:
  - graphify/document
  - graphify/INFERRED
  - community/Community_348
---

# After the eleven: the sizes of a design under a click (2026-12-11)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsVIEWER_FIXES|docs/reports/VIEWER_FIXES.md]] › The eleven fixes from the test of the web viewer
> **After the eleven: the sizes of a design under a click (2026-12-11)**
>
> Asked for by the owner while testing steps #1 to #7 in the viewer (`DECISIONS.md`, U48). A click on
> a face of a file already gave its numbers (item 10). A click on a face of a design gave only the
> shape and the feature by name. **Implemented & Measured**, not committed:
>
> - **The request.** `GET models/:id/face?patch=N` now also answers for a face of a basic shape of a
>   design (`apps/service/face.cpp`, `design_face_json`): the shape with its sizes as the design
>   states them, each with the parameter that holds it; the feature that names the face, with its
>   note; and the face as it is on the finished part, with its surface, the edges where it meets
>   other shapes, and those shapes. The last part comes from the faces the engine works out for a
>   design (`boundary/table.h`), which `DesignFaces::model()` now hands out. A design without them
>   (one with an offset) gives its sizes only.
> - **The page.** Two rows in the panel under the picture: "Sizes", and "The face, on the part". An
>   edge of a design has no number, and a neighbour is named by its shape and side.
> - **Measured.** `ServiceTest.APickedFaceOfADesignGivesItsSizes`, on
>   `tests/data/shape/block_with_hole_feature.shape.json`: the wall of the hole gives diameter 10
>   with the parameter `hole_diameter`, height 20, the feature H1 with its note, a cylinder of radius
>   5 with two circles of radius 5, and the block's two flat faces beside it. The top of the block
>   gives 40, 30 and 12 and a plane at z = 6. The service tests pass 16 of 16 with MSVC and 16 of 16
>   with clang-cl, the page's tests 15 of 15, the format check on 214 files, the layering check 5 of
>   5. The full suites were not run again for this change.
> - **Not touched.** How the surface is formed: nothing under `src/mesh`, and no surface path of the
>   service or the page.
> - **Not built.** Changing a size from the page. The service still has no request that changes a
>   model.

Open in VS Code: [docs/reports/VIEWER_FIXES.md:113](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md:113)
<!-- context:end -->

## Connections
- [[dot-model()]] - `references` [INFERRED]
- [[The eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]
- [[design_face_json()]] - `references` [INFERRED]

#graphify/document #graphify/INFERRED #community/Community_348