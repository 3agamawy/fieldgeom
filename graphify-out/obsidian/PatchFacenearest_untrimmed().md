---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 329"
location: "L897"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# PatchFace::nearest_untrimmed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::nearest_untrimmed` · in [[patch.cpp]] · [src/brep/patch.cpp:897](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:897)

```cpp
PatchFoot PatchFace::nearest_untrimmed(const Vec3& p) const {
  return PatchSolver(*this, p, kInf, false).run();
}
```
<!-- context:end -->

## Connections
- [[dot-PatchSolver()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `method` [EXTRACTED]
- [[PatchFoot]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329