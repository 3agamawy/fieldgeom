---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L1523"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# #20, the rest. Composable Python layer: geometry as code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan › Phase 3: deeper engine
> **#20, the rest. Composable Python layer: geometry as code**
>
> - **Goes with:** M7. Its first part, shapes written in Python, runs in Phase 1 after #5 (U40).
>   Its second part, a vocabulary in the style language models write most, runs in Phase 2 after
>   #35 (U58).
> - **Planned / Roadmap (Modelled, not yet measured):** `python/` grows into an authoring layer with
>   reusable sub-assemblies, constraints on parameters and bindings to processes. It compiles
>   deterministically to the `.shape.json` of #5.
> - **Implemented & Measured:** the Python package loads parts, asks distances and runs simulations
>   through a small C interface with ctypes and NumPy ([[docsDECISIONS|DECISIONS.md]], G34;
>   [[SIMULATE|reports/SIMULATE.md]]). It does not write shapes. A shape file is written by
>   hand or by a tool.
> - **How it would be checked (proposal):** the same script gives the same bytes on every run and
>   platform.
>

Open in VS Code: [docs/ROADMAP.md:1523](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1523)
<!-- context:end -->

## Connections
- [[Phase 3 deeper engine]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292