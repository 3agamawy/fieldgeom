---
source_file: "docs/specs/STEPS_23_24.md"
type: "document"
community: "Community 84"
location: "L97"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# What exists today

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[STEPS_23_24|docs/specs/STEPS_23_24.md]] › Steps #23 and #24: draft pass marks
> **What exists today**
>
> **Implemented & Measured.** The faces of an imported part with their surfaces, edges and
> neighbours (`reports/VIEWER_FIXES.md`, item 10). For designs: named sizes, edit commands with undo
> and redo, and a state for every declared feature (`reports/P2.md`, criteria 25 to 29). On an
> imported part `fg features` recognises nothing (`tests/data/step/bracket.stp`, 2026-12-11: 13 of
> 13 faces in no feature).
>
> **Tried by hand on 2026-12-11, not a test of the repository.** On a designed plate with eight
> declared features: a hole moved across the edge of the plate is reported `changed`, and a hole
> moved into the bore is reported `broken`. A bore widened into a neighbouring boss changes no
> state, because a neighbour is judged only by the rules of its own kind. That is the gap the
> boundary reasons of #24 close.

Open in VS Code: [docs/specs/STEPS_23_24.md:97](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_23_24.md:97)
<!-- context:end -->

## Connections
- [[Steps 23 and 24 draft pass marks]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84