---
source_file: "README.md"
type: "concept"
community: "Community 280"
location: "L145"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_280
---

# Phase 1 build plan in the current order (steps 1 to 4, Gate S1)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits › What is new: four points
> - *Implemented & Measured:* one engine answers the command line, Python and the web viewer. A click
>   in the viewer is a ray through the field, and the worst of 2,000 lands 3.3e-8 mm off
>   ([[reportsP4|P4]]). A step of 0.1 mm in an STL scan shows as 0.1 mm, within 0.001 mm. A
>   parameter edit is a command, after which the engine works out what became of every feature, for
>   example a hole that now breaks out. From Python, 837 versions of a design a second are simulated
>   against a fixture, with 100 tool motions each, on a simple block, and 209 on a milled test part
>   ([[SIMULATE|simulations]]). The same shape always gives the same bytes in its
>   file, and the file is frozen as version 1 with a published schema (#5). A design is written in
>   Python as functions and saved as that file: 17 files rebuilt that way give the bytes the engine
>   writes (#20, first part, [[reportsSTEPS_1_TO_7|report]]).
> - *Implemented & Measured, Phase 1.5* ([[reportsPHASE_1_5|report]], 11 December 2026; its pass marks still wait for the
>   owner's review). The surface is formed in three ways that can be chosen side by side: today's
>   checked triangles, a direct view straight from the field, and kept surface points that are
>   filled again only where an edit changed something (#8). On a hole dragged across the edge of
>   a plate, the time from the edit to the picture is 0.039 s for the triangles, 0.013 s for the
>   direct view and 0.015 s for the points, on a GTX 1080 at 160 x 120 pixels. Against rays of the
>   float64 reference the direct view has 0 wrong pixels there and on a public torsion spring. Each
>   point is drawn as its own piece of the surface, cut where its face ends: on the plate no gap is
>   drawn closed, on the thin wire of the spring 188 to 265 pixels a picture still are. The direct
>   view follows the page's cut. A size changed in the page is
>   evaluated in place: 0.0011 s through the service, against 0.053 s for the same file opened cold
>   (#26), and earlier results are marked stale until they are run again (#27). A scan is read by
>   status, with the share of every face it covers (#9). Curvature, wall thickness, corner radius
>   against a tool, reach and clearance are queries of the engine (#10, #11). Round holes, bosses
>   and cones of an imported STEP part are recognised by the side the material is on, and a
>   recognised one is resized, moved or removed with undo, as an operation on the field: the STEP
>   file is never written (#23, #24).
> - *Not there yet:* no path is chosen as the page's first, and the targets for edit time and
>   memory are open. The triangle picture of a STEP part is the slow side: 839 ms, against 11 ms
>   for Open CASCADE ([[RACE|race]]). An edited import cannot be saved yet.
> - *Planned / Roadmap (Modelled, not yet measured):* calibrated tools and certified G-code (#13,
>   #14), and the rest of authoring in Python: features, datums, profiles and revolves (#20).

Open in VS Code: [README.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:145)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `semantically_similar_to` [INFERRED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_280