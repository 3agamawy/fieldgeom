---
source_file: "README.md"
type: "concept"
community: "Community 73"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_73
---

# All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)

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
> - *Implemented & Measured, Phase 2, first milestone* ([[reportsPHASE_2_M1|report]],
>   11 December 2026; its pass marks were accepted by the owner that day; on the float64 reference on the
>   processor only, nothing of it on the GPU yet). The first cut. A tool is a stack of round stages
>   in `(r, z)`: ball, flat and bull ends, with shank and holder as further stages. The stock is a
>   starting shape minus what the tool swept, with a state after every move. A ball end of radius
>   2 mm leaves a ridge between two passes 0.1 mm apart whose height has a closed form,
>   0.000625097686779504 mm: the engine encloses it with a half-width of 4.7e-10 mm, by a search
>   over boxes and not by sampling (C1). In the material an answer is the true distance. In the
>   air it is a lower bound, and it is called exact only where a point of the surface was found
>   that near: of 600 points, 452 were exact and 148 a lower bound, and none said more than is
>   true (#31). The same setup 1,000,000 mm from machine zero, turned and tilted, gives the answers
>   of the one at machine zero within its stated bounds, and a point of one frame asked of a field
>   of another is refused by name (#32). A batch that does not fit its memory is answered in tiles
>   with the bits of the whole run, and a planted fault is reported and no wrong answer leaves
>   (#33, as a layer that is not yet under the GPU).
> - *Not there yet:* no path is chosen as the page's first, and the targets for edit time and
>   memory are open. Cuts are straight moves on the processor: no G-code is read, nothing is
>   played back, and no sweep runs on the GPU. The triangle picture of a STEP part is the slow side: 839 ms, against 11 ms
>   for Open CASCADE ([[RACE|race]]). An edited import cannot be saved yet.
> - *Planned / Roadmap (Modelled, not yet measured):* calibrated tools and certified G-code (#13,
>   #14), and the rest of authoring in Python: features, datums, profiles and revolves (#20).

Open in VS Code: [README.md:163](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:163)
<!-- context:end -->

## Connections
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Phase 3 deeper engine_1]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last_1]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_73