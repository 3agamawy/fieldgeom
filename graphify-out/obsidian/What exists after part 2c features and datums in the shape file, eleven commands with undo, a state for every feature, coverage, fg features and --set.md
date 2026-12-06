---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 123"
location: "L183"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_123
---

# What exists after part 2c: features and datums in the shape file, eleven commands with undo, a state for every feature, coverage, fg features and --set

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2c: the feature layer
> **What exists**
>
> - **Features** (`include/fieldgeom/graph/feature.h`): a record that says what a piece of the graph
>   is. It has a kind from a fixed catalogue of 27 (hole, counterbored hole, pocket, slot, boss, rib,
>   fillet, chamfer, patterns, and so on), the nodes that make it, named faces ("wall", "floor",
>   "entry"), the faces of other features it was placed on, relations and a note. **Datums** are
>   named points, axes, planes and frames. Both are stored in the shape file. The example
>   `tests/data/shape/block_with_hole_feature.shape.json` is 968 bytes.
> - **Commands and undo** (`graph/history.h`): eleven commands, applied all or none, and a history
>   with undo and redo.
> - **A state for every feature** (`feature/check.h`): ok, changed, broken, not checked, waiting or
>   missing, worked out from the field after every edit, with what failed, where, and what to do.
> - **Coverage**: every surface of a shape is either in a feature or listed as unrecognised.
> - **`fg features <file>`** prints all of it, and **`--set name=value`** on `features` and `probe`
>   tries an edit of a parameter without writing the file. `fg probe` names the feature and the face
>   name of the nearest surface. `fg features` on the example takes 0.7 s.
>

Open in VS Code: [docs/reports/P2.md:183](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:183)
<!-- context:end -->

## Connections
- [[Part 2c the feature layer; 335 of 335 tests pass on both compilers at the quick tier]] - `references` [EXTRACTED]
- [[features.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_123