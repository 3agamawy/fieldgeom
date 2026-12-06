---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L676"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:676](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:676)

```cpp
  void vec(const Vec3& v) {
    f64(v.x);
    f64(v.y);
    f64(v.z);
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-f64()]] - `calls` [EXTRACTED]
- [[dot-frame()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_1]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data