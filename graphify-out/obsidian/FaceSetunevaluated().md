---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L394"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::unevaluated()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::unevaluated` · in [[face_set.cpp]] · [src/brep/face_set.cpp:394](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:394)

```cpp
double FaceSet::unevaluated(const Vec3& p) const {
  double least = kInf;
  for (const std::uint32_t index : data_->boxes) {
    least = std::min(least, box_distance(data_->faces[index].box, p));
  }
  return least;
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17