---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1368"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .CrossingSearch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1368](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1368)

```cpp
  CrossingSearch(const FaceSet& set, const Model& model)
      : set_(set), model_(model), box_(set.info().bounds) {
    size_ = norm(box_.hi - box_.lo);
  }
```
<!-- context:end -->

## Connections
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[FaceSetbuild_with()]] - `calls` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151