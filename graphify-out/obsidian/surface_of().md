---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 56"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# surface_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcurvature.cpp]] · [src/brep/curvature.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp:161)

```cpp
FaceSurface surface_of(const FaceSet& set, std::uint32_t face) {
  FaceSurface out;
  const FaceSet::Data& d = set.data();
  if (face >= d.of_model.size() || d.of_model[face] == kNoIndex) {
    out.why = "the solid has no such face";
    return out;
  }
  const PFace& f = d.faces[d.of_model[face]];
  if (!f.exact) {
    out.why = "the face is not evaluated: only a box around it is known";
    return out;
  }
  out.found = true;
  out.g = f.g;
  out.free = f.free;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-data()_1]] - `calls` [INFERRED]
- [[FaceSet_23]] - `references` [EXTRACTED]
- [[FaceSurface]] - `references` [EXTRACTED]
- [[brepcurvature.cpp]] - `contains` [EXTRACTED]
- [[curvature()_1]] - `calls` [EXTRACTED]
- [[uint32_t_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56