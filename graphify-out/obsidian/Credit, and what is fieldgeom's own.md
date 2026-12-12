---
source_file: "docs/REFERENCES.md"
type: "document"
community: "Community 282"
location: "L99"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_282
---

# Credit, and what is fieldgeom's own

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[REFERENCES_1|docs/REFERENCES.md]] › References: prior art, what fieldgeom takes from it, and where it differs
> **Credit, and what is fieldgeom's own**
>
> **Prior art.** The building blocks are not ours:
>
> - evaluating implicit functions on intervals, isolating roots and the non-degeneracy test: Snyder
>   1992 and Duff 1992;
> - pruning an expression over a spatial hierarchy by interval results: Keeter 2020;
> - sphere tracing with Lipschitz bounds: Hart 1996;
> - the algebra of ray spans through CSG: Roth 1982 and BRL-CAD;
> - CSG along a ray from nearest hits alone: Kensler 2006;
> - a certificate per query that may say "unknown": Pei 2026;
> - the sign from the nearest face, edge or vertex: Bærentzen and Aanæs 2005;
> - dual contouring: Ju and others 2002;
> - the swept field of a tool as the least distance to the tool over its motion, seen from the
>   tool's frame, and the cusp between two passes as the test of it: Sullivan and others 2012
>   (in use since Phase 2, milestone 1, for straight moves; [[docsARCHITECTURE|ARCHITECTURE.md]],
>   sections 8 and 15);
> - the distance to a box with a rounded corner in closed form, used for one stage of a tool in
>   `(r, z)`: a formula in common use in graphics, known from I. Quilez's pages on distance
>   functions. It was written from the formula as commonly stated; the page was not fetched for
>   this step;
> - geometry as code and fields that relate engineering bodies: Courter and Gradient Control
>   Laboratories.
>
> **fieldgeom's own** is their combination, and what it is combined for:
>
> 1. Every answer says whether it is a certified distance or only a lower bound, so the field can be
>    used to measure. Implemented & Measured.
> 2. The face and the assembly occurrence of the STEP file are carried through the field. Implemented
>    & Measured. Since Phase 2, milestone 1, a surface that a tool cut names its move and the zone
>    of the tool: Implemented & Measured on the float64 reference
>    ([[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]). Blends are planned (#1).
> 3. STEP faces are evaluated as the file states them, analytic and freeform, with no voxels and no
>    triangles in between. Implemented & Measured.
> 4. Tools calibrated on the shop floor, and G-code certified against them before the machine runs.
>    Planned (#13, #14).
>
> How far each of these is new against libfive and nTop in detail has not been reviewed (D3).
>

Open in VS Code: [docs/REFERENCES.md:99](vscode://file/C:/Users/3agamawy/fieldgeom/docs/REFERENCES.md:99)
<!-- context:end -->

## Connections
- [[References prior art, what fieldgeom takes from it, and where it differs]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_282