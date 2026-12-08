---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 91"
location: "L1142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# .CrossingSearch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1142](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1142)

```cpp
  explicit CrossingSearch(const FaceSet& set) : set_(set), box_(set.info().bounds) {
    size_ = norm(box_.hi - box_.lo);
  }
```
<!-- context:end -->

## Connections
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[FaceSet_17]] - `references` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91