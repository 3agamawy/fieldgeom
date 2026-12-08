---
source_file: "docs/reports/SIMULATE.md"
type: "document"
community: "Community 300"
location: "L40"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_300
---

# A changed design without starting over

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SIMULATE|docs/reports/SIMULATE.md]] › Small changes with a fixture, and simulations an AI can call
> **A changed design without starting over**
>
> The table of faces is now only needed for some of the distances and for pictures. Its check against
> the formula took 85% to 95% of the time and runs on several threads now. Curves where two surfaces
> meet are remembered, so a change works out only those that it moved.
>
> | Design | From the start, 1 thread | After a change, 4 threads |
> |---|---|---|
> | `block_with_hole` | 7.7 ms | 3.6 ms |
> | `demo_block` | 18.9 ms | 6.7 ms |
> | `milled_part` | 262 ms | 91 ms |
>

Open in VS Code: [docs/reports/SIMULATE.md:40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/SIMULATE.md:40)
<!-- context:end -->

## Connections
- [[Small changes with a fixture, and simulations an AI can call]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_300