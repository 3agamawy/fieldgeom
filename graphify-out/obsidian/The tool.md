---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 40"
location: "L40"
tags:
  - graphify/document
  - graphify/INFERRED
  - community/Community_40
---

# The tool

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]] › Phase 2, milestone 1: C1 and steps #31, #32 and #33: results
> **The tool**
>
> `include/fieldgeom/sweep/profile.h`, `src/sweep/profile.cpp`. A tool is a stack of round stages
> in `(r, z)`. A stage has a radius, a corner radius, a bottom and a top, each an interval, and the
> zone of the tool it is. `ball_end`, `flat_end` and `bull_nose` make nominal tools, and
> `with_stage` puts a shank or a holder on top. A profile that cannot be used is refused in words:
> no stage, a corner larger than the radius, a top below the corner, a number that is not finite.
>
> The distance to a stage is one closed form in `(r, z)`, monotone in its two arguments, so the
> same formula gives the enclosure for a box of points and for a tool whose numbers are ranges. A
> test asks a tool whose radius is a range and checks that the answer holds the answers of the
> smallest and the largest tool the range allows.
>

Open in VS Code: [docs/reports/PHASE_2_M1.md:40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:40)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]
- [[ball_end()]] - `references` [INFERRED]
- [[bull_nose()]] - `references` [INFERRED]
- [[flat_end()]] - `references` [INFERRED]
- [[with_stage()]] - `references` [INFERRED]

#graphify/document #graphify/INFERRED #community/Community_40