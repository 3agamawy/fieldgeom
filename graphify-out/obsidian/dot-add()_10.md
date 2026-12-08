---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L769"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::add` · in [[patch.cpp]] · [src/brep/patch.cpp:769](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:769)

```cpp
  void add(const Found& f) {
    if (!(f.lo > best_)) {
      found().push_back(f);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-found()]] - `calls` [INFERRED]
- [[dot-leaf()_3]] - `calls` [EXTRACTED]
- [[dot-settle()_1]] - `calls` [EXTRACTED]
- [[Found]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153