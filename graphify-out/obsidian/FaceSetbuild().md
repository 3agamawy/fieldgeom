---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 240"
location: "L1480"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# FaceSet::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1480](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1480)

```cpp
std::shared_ptr<const FaceSet> FaceSet::build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics) {
  return build_with(model, solid, tolerance, nullptr, diagnostics);
}
```
<!-- context:end -->

## Connections
- [[dot-build_with()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240