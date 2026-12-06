---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# FaceSet::in_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::in_trim` · in [[face_set.cpp]] · [src/brep/face_set.cpp:230](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:230)

```cpp
Tri FaceSet::in_trim(std::uint32_t face, const Vec3& q) const {
  const Data& d = *data_;
  if (face >= d.of_model.size() || d.of_model[face] == kNoIndex) {
    return Tri::Maybe;
  }
  const PFace& f = d.faces[d.of_model[face]];
  if (!f.exact) {
    return Tri::Maybe;
  }
  return fg::brep::in_trim(d, f, foot(f.g, q).point);
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_3]] - `calls` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity