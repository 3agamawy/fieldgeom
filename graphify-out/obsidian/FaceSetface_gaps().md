---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L420"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::face_gaps()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::face_gaps` · in [[face_set.cpp]] · [src/brep/face_set.cpp:420](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:420)

```cpp
std::vector<std::pair<std::uint32_t, double>> FaceSet::face_gaps() const {
  std::vector<std::pair<std::uint32_t, double>> out;
  for (const Data::Loose& l : data_->loose) {
    out.emplace_back(data_->faces[l.face].model_face, l.gap);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[pair_3]] - `references` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]
- [[vector_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17