---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L854"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .gap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::gap` · in [[patch.cpp]] · [src/brep/patch.cpp:854](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:854)

```cpp
  // What may stay open. It grows once a point has used up its share of cuts.
  double gap() const {
    return budget_ >= 0 ? kPatchGap : kPatchGap * (1.0 - 32.0 * budget_ / kBudget);
  }
```
<!-- context:end -->

## Connections
- [[dot-settle()_1]] - `calls` [EXTRACTED]
- [[Item 5. Every public file with today's engine]] - `references` [INFERRED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153