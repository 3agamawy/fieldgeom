---
source_file: "docs/reports/RACE.md"
type: "document"
community: "Community 280"
location: "L26"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# Again, with designs answered by their formulas

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RACE|docs/reports/RACE.md]] › fieldgeom against Open CASCADE and CadQuery
> **Again, with designs answered by their formulas**
>
> Later on 2026-12-07, for fieldgeom only. The same 8 designs and points, average milliseconds on the
> GPU. The old program was run again next to it, because getting ready had been measured too slow above
> (a STEP file takes 25 ms and not 47). The numbers of Open CASCADE and CadQuery are those above.
>
> | Engine | Get the part ready | Ready and 10,000 distances | Make the picture |
> |---|---|---|---|
> | Open CASCADE | 101 | 3,420 | 11 |
> | CadQuery | 101 | 11,060 | 33 |
> | fieldgeom, STEP | 25 | 27 | 839 |
> | fieldgeom, design, old: table and bricks | 85 | 86 | 784 |
> | fieldgeom, design, new: formula first | 0.7 | 74, all exact | 576 |
> | fieldgeom, design, formula alone | 0.7 | 1.7, 98.8% exact | |
>
> - **When every distance has to be exact, little is gained.** Six of the 8 designs have 9 to 587 points
>   in 10,000 that the formula is not certain of, and the table is made for those. The formula alone
>   gives their side and a safe bound.
> - **The picture is drawn from the formula** where no shapes had to be joined up: 2.6 times as fast on
>   average for 6 designs. The two with rounded pockets are drawn from the table as before. They take
>   about 30% longer, because the table is now made for the picture and not when the file is opened.
> - All 80,000 answers are certified, and agree with the old ones within 0.0006 mm.
>

Open in VS Code: [docs/reports/RACE.md:26](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/RACE.md:26)
<!-- context:end -->

## Connections
- [[fieldgeom against Open CASCADE and CadQuery]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280