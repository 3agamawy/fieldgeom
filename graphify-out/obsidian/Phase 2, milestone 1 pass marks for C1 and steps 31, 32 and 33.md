---
source_file: "docs/specs/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# Phase 2, milestone 1: pass marks for C1 and steps #31, #32 and #33

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsPHASE_2_M1|docs/specs/PHASE_2_M1.md]]
> **Phase 2, milestone 1: pass marks for C1 and steps #31, #32 and #33**
>
> The first milestone of Phase 2 ([[ROADMAP|ROADMAP.md]]). The owner ordered Phase 2 on
> 2026-12-11 in four milestones, the first being "Specs & Foundations (`#31`, `#32`, `#33`, `C1`)"
> (`DECISIONS.md`, U57). As in Phase 1.5 (U51), the pass marks are written here by the writer
> before each step is built, and the owner reviews them at the stop that ends the milestone. What
> was measured is in [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]. **The owner accepted the
> marks as written on 2026-12-11** (`DECISIONS.md`, U59).
>
> Marks are numbered on from 145, the last mark of Phase 1.5.
>
> **Sign convention: NEGATIVE inside (union = min). Units: millimetres.**
>
> Rules for every step:
>
> - The float64 reference on the processor comes first. Nothing of this milestone runs on the GPU:
>   sweeps on the GPU come with C2, and the mark for them is set there.
> - Every answer says certified, bound-only or unknown. A flag is raised only by a value whose bound
>   proves it. "Cannot say" is an answer of its own.
> - Measured and planned stay apart in every document. A number is written only when it was
>   measured, with its conditions.
> - Engine-made things are fields: stock, tool and fixture are built as fields, never through STEP.
> - No B-rep modelling kernel, none of the approaches of X1 to X8, and no `LICENSE` file (U39, U45).
> - Geometry modules hold no process terms (`tools/check_layering.cmake`, step #6). The shape of a
>   tool and the places it takes are geometry. Feeds and speeds are not part of this milestone.
> - At the end the whole suite runs with MSVC and with clang-cl, and the format check runs.
>
> **The tool: a nominal shape first, a measured one later**
>
> The owner's item 4 (U57): the early steps of Phase 2 use nominal tools, shaped so that a tool
> measured on a presetter (#13, #14) plugs in late in the phase without a change of the sweep.
>
> **What is built (`fieldgeom/sweep/profile.h`).** A tool is a stack of round stages about one
> axis, given in `(r, z)`: `r` is the distance from the axis, `z` runs along it, and the tip is at
> `z = 0`. A stage has a radius, a corner radius, a bottom and a top. Corner 0 is a flat end, corner
> equal to the radius a ball end, anything between a bull nose. Three things make the later step
> plug in:
>
> - **Every number of a stage is an interval.** A nominal tool has thin ones. A measured tool has
>   the widths of its measurement, and its distance is then the enclosure of the distances of every
>   tool those numbers allow: the lower end belongs to the largest such tool, the upper end to the
>   smallest. These are the two envelopes of #13.
> - **Every stage says which zone of the tool it is**, with the roles the 64-bit record holds since
>   step #1: cutting flute, shank, holder and so on. The record of a cut surface names the stage.
> - **The distance to a stage is a closed form in `(r, z)`**, the same one for a point and for a
>   box of points.
>
> Not built: tapered and barrel stages (they come with #15), and the centre of a flat end that does
> not cut.
>
> **C1. The cusp, and the tests that belong to sweeps**
>
> The case and the method are those of [[specsC1|C1.md]]: a cube of 20 mm, a ball end of radius 2 mm,
> 41 passes 0.1 mm apart with the tip at `z = 19`, and the height of the ridge between two passes,
> which is `R - sqrt(R^2 - (s/2)^2)` = 0.000625097686779504 mm.
>
> **What is built.**
>
> - **The swept field (`fieldgeom/sweep/sweep.h`).** The field at a point is the least distance to
>   the tool over every place the tool takes. A stage is convex, so its distance along a straight
>
> *… 121 more lines in the source.*

Open in VS Code: [docs/specs/PHASE_2_M1.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/PHASE_2_M1.md:1)
<!-- context:end -->

## Connections
- [[31. Stock state, and what an answer may claim]] - `contains` [EXTRACTED]
- [[32. Frames of several bodies]] - `contains` [EXTRACTED]
- [[33. Limits of memory and time_1]] - `contains` [EXTRACTED]
- [[C1. The cusp, and the tests that belong to sweeps]] - `contains` [EXTRACTED]
- [[Not in this milestone]] - `contains` [EXTRACTED]
- [[The tool a nominal shape first, a measured one later]] - `contains` [EXTRACTED]
- [[specsPHASE_2_M1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_136