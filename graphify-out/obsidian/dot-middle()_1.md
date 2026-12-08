---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L762"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .middle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::middle` · in [[patch.cpp]] · [src/brep/patch.cpp:762](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:762)

```cpp
  // How far the middle of the part's corners is, squared.
  double middle(const Control* c) const {
    const auto dv = static_cast<std::size_t>(f_.surface_.dv);
    const Vec3 m = 0.25 * (patch::place(c[0]) + patch::place(c[dv]) +
                           patch::place(c[size_ - 1 - dv]) + patch::place(c[size_ - 1]));
    return dot(m - p_, m - p_);
  }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_3]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_153