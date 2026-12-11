---
source_file: "README.md"
type: "concept"
community: "Community 84"
location: "L145"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_84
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
> - *Not there yet:* the picture is still a triangle mesh, which the engine draws from the field and
>   checks against it. It is the slow side: 839 ms, against 11 ms for Open CASCADE
>   ([[RACE|race]]).
> - *Planned / Roadmap (Modelled, not yet measured):* two live ways to form the surface, measured
>   beside today's checked triangles, with edits by dragging (#8), inspection and DFM queries (#9 to
>   #11), calibrated tools and certified G-code (#13, #14), and the rest of authoring in Python: features,
>   datums, profiles and revolves (#20).

Open in VS Code: [README.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:145)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `semantically_similar_to` [INFERRED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_84