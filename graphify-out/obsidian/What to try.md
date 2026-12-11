---
source_file: "docs/RUNBOOK.md"
type: "document"
community: "Community 306"
location: "L58"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_306
---

# What to try

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RUNBOOK|docs/RUNBOOK.md]] › Runbook: the web viewer
> **What to try**
>
> 1. Drop a STEP file on the page, or press **Open a file**. The outline comes first, then the solid.
>    The bar names the round and step of the drawing; a first picture of the solid shows on the way.
>    Above "Outline after …", the page says how much of the solid and of a cut the GPU answered and
>    how much the processor, or why the GPU was not used.
> 2. Left side: **Not read** lists what the file holds that was not converted, with the reason.
>    **Loosest seams** lists where the file's edges and faces miss each other most.
> 3. Click the part. The engine follows the click in the field and says the place, the face and the
>    error bound. **The face** gives the face's numbers as the file has them: radius and diameter,
>    axis, cone angle and end radii, the normal of a plane, its edges and the faces next to it. A
>    second click adds the distance from the first one: compare it with the drawing.
> 4. Type a place such as `20 15 3` and press **Probe**: the distance from there to the surface.
>    Negative is inside the material.
> 5. **Cut** x, y or z, and move the slider. The cut shows the distance, the error bound, the nearest
>    face or the status.
> 6. Drop an STL of the same part on the page. Blue is too little material, orange is too much. Its
>    numbers are read as millimetres. The map looks from the STL to the part, so a piece that is
>    missing from the STL altogether shows only as a gap.
> 7. Click a part or a face in the tree on the left to light it up.
> 8. Open a second file and switch between the tabs: each keeps its camera and cut. A reload of the
>    page shows the finished solids again without drawing them.
>
> Dragging turns the part, the wheel zooms, the right mouse button moves it.
>
> Parts with freeform (B-spline) faces work too. Where the GPU cannot decide, as close to some of
> their edges, the processor answers, and that is slow. Everything that runs long has a Cancel button.
> Clicks work without the solid.
>

Open in VS Code: [docs/RUNBOOK.md:58](vscode://file/C:/Users/3agamawy/fieldgeom/docs/RUNBOOK.md:58)
<!-- context:end -->

## Connections
- [[Runbook the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_306