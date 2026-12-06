---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L681"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:681](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:681)

```cpp
  void frame(const Frame3& f) {
    vec(f.origin);
    vec(f.x);
    vec(f.y);
    vec(f.z);
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-surface()_1]] - `calls` [EXTRACTED]
- [[dot-vec()]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data