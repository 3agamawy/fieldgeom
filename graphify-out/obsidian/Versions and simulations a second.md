---
source_file: "docs/reports/SIMULATE.md"
type: "document"
community: "Community 133"
location: "L12"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_133
---

# Versions and simulations a second

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SIMULATE|docs/reports/SIMULATE.md]] › Small changes with a fixture, and simulations an AI can call
> **Versions and simulations a second**
>
> A part that is a design, a fixture of two solids (one design and one STEP file), and a 6 mm
> ball-nosed tool in a holder (79 balls). 100 straight motions of 100 places each, asked from Python.
>
> | | `block_with_hole` | `milled_part` |
> |---|---|---|
> | First call, fixture prepared and copied to the GPU | 160 ms | 157 ms |
> | The same call again | 2.5 ms | 6.9 ms |
> | 1,000 versions in one call | 1.19 s | 4.78 s |
> | Versions a second, 100 motions each | 837 | 209 |
> | Motions a second | 83,700 | 20,900 |
>
> The motions and the fixture stay on the GPU between calls. A version is a new formula, worked out in
> 0.004 ms (`block_with_hole`) to 0.1 ms (`milled_part`). `milled_part` is slower because its formula
> has 18 shapes.
>

Open in VS Code: [docs/reports/SIMULATE.md:12](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/SIMULATE.md:12)
<!-- context:end -->

## Connections
- [[Small changes with a fixture, and simulations an AI can call]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_133