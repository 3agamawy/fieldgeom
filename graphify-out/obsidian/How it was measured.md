---
source_file: "docs/reports/RACE.md"
type: "document"
community: "Community 133"
location: "L49"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_133
---

# How it was measured

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[RACE|docs/reports/RACE.md]] › fieldgeom against Open CASCADE and CadQuery
> **How it was measured**
>
> Open CASCADE and CadQuery have no geometry on the GPU. Both were called from
> Python, with the distances spread over 8 processes. Open CASCADE is a general kernel and is not made
> for many single distances. Left out: 3 of 20 BenchCAD parts that fieldgeom cannot answer yet, 2 that
> Open CASCADE was not run on, and 2 designs whose Open CASCADE run was short of memory. The numbers of
> every part are in `race.json`. The programs are `bench/engine_race.cpp` and `tools/race.py`.
>
> To compare another GPU with the GTX 1080: `speedtest/README.md`.

Open in VS Code: [docs/reports/RACE.md:49](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/RACE.md:49)
<!-- context:end -->

## Connections
- [[fieldgeom against Open CASCADE and CadQuery]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_133