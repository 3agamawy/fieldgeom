---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 240"
location: "L1334"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# .CrossingSearch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1334](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1334)

```cpp
  explicit CrossingSearch(const FaceSet& set) : set_(set), box_(set.info().bounds) {
    size_ = norm(box_.hi - box_.lo);
  }
```
<!-- context:end -->

## Connections
- [[CrossingSearch]] - `method` [EXTRACTED]
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[FaceSetbuild_with()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240