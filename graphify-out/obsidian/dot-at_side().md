---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .at_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer::at_side` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:124)

```cpp
  Vec3 at_side(int k, double side, double part) const {
    const double other = lo_[1 - k] + part * (hi_[1 - k] - lo_[1 - k]);
    return k == 0 ? point_at(s_, side, other).at : point_at(s_, other, side).at;
  }
```
<!-- context:end -->

## Connections
- [[dot-PatchTracer()]] - `calls` [EXTRACTED]
- [[dot-follow()_1]] - `calls` [EXTRACTED]
- [[dot-walk()_2]] - `calls` [EXTRACTED]
- [[PatchTracer]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[point_at()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_155