---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L355"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::inside_by_rays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::inside_by_rays` · in [[face_set.cpp]] · [src/brep/face_set.cpp:355](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:355)

```cpp
Tri FaceSet::inside_by_rays(const Vec3& p) const { return by_rays(*data_, scratch_for(*data_), p); }
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[scratch_for()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17