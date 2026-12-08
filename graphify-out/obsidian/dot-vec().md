---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1009"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1009](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1009)

```cpp
  void vec(const Vec3& v) {
    f64(v.x);
    f64(v.y);
    f64(v.z);
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151