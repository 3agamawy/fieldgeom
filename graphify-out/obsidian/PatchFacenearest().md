---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 153"
location: "L893"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_153
---

# PatchFace::nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::nearest` · in [[patch.cpp]] · [src/brep/patch.cpp:893](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:893)

```cpp
PatchFoot PatchFace::nearest(const Vec3& p, double limit) const {
  return PatchSolver(*this, p, limit, true).run();
}
```
<!-- context:end -->

## Connections
- [[dot-PatchSolver()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[PatchFoot]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_153