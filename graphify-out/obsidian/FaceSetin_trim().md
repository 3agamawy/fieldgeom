---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L376"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::in_trim()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::in_trim` · in [[face_set.cpp]] · [src/brep/face_set.cpp:376](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:376)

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
  if (f.free != nullptr) {
    const PatchFoot at = f.free->nearest_untrimmed(q);
    return f.free->inside(at.u, at.v);
  }
  return fg::brep::in_trim(d, f, foot(f.g, q).point);
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_6]] - `calls` [EXTRACTED]
- [[uint32_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17