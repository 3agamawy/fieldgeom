---
source_file: "docs/reports/FORMULA.md"
type: "document"
community: "Community 333"
location: "L100"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_333
---

# What it does not do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FORMULA_11|docs/reports/FORMULA.md]] › The formula of a design on the GPU
> **What it does not do**
>
> This list is from 2026-12-07. The section above replaces its first and last points.
>
>
> - **It slows down with the number of shapes.** At 18 shapes the bricks are 2 to 3 times as fast, once
>   they are made. For many toolpaths on one complex design that does not change, bricks stay better.
> - **Other pockets drawn in pieces**, such as an L, keep their seams, and tool places near those can be
>   unsure.
> - **The stated error grows with the size of the part.** `milled_part` is 100 mm long and has
>   the 0.0015 mm above. Larger parts are not measured.
> - **No design that holds a STEP solid** (B14).
> - **`18-hole-features` is a weak spot.** From above it does 6,925 toolpaths a second by its formula
>   and 13,390 by bricks, and 60,082 of 2,048,000 places are unsure. Not understood yet.
>
> `fg` and the engine's interface ask the formula first (`RACE.md`).
>

Open in VS Code: [docs/reports/FORMULA.md:100](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FORMULA.md:100)
<!-- context:end -->

## Connections
- [[The formula of a design on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_333