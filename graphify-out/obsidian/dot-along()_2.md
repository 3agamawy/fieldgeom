---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L702"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# .along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSolver::along` · in [[patch.cpp]] · [src/brep/patch.cpp:702](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:702)

```cpp
  // A lower bound of the distance to the part: how far it is at least along the way n.
  double along(const Control* c, const Vec3& n) const {
    const double at = dot(p_, n);
    double least = kInf;
    for (std::size_t i = 0; i < size_; ++i) {
      const double one = (c[i].x * n.x + c[i].y * n.y + c[i].z * n.z) / c[i].w - at;
      least = std::min(least, one);
    }
    return least - err_;
  }
```
<!-- context:end -->

## Connections
- [[dot-settle()_1]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchSolver]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_153