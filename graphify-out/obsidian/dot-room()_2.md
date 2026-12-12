---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L684"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .room()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::room` · in [[patch.cpp]] · [src/brep/patch.cpp:684](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:684)

```cpp
  // Room for the control points of the parts on the stack.
  Control* room(int slot) const {
    thread_local std::vector<Control> all;
    const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
    if (all.size() < needed) {
      all.resize(needed);
    }
    return &all[static_cast<std::size_t>(slot) * size_];
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_4]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153