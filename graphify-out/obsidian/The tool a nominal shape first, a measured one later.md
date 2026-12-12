---
source_file: "docs/specs/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L28"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# The tool: a nominal shape first, a measured one later

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsPHASE_2_M1|docs/specs/PHASE_2_M1.md]] › Phase 2, milestone 1: pass marks for C1 and steps #31, #32 and #33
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

Open in VS Code: [docs/specs/PHASE_2_M1.md:28](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/PHASE_2_M1.md:28)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 pass marks for C1 and steps 31, 32 and 33]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_136