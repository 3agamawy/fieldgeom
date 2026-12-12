---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1570"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# FaceSet::build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::build` · in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1570](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1570)

```cpp
std::shared_ptr<const FaceSet> FaceSet::build(const Model& model, std::uint32_t solid,
                                              double tolerance, Diagnostics& diagnostics,
                                              const FaceSetOptions& options) {
  return build_with(model, solid, tolerance, nullptr, diagnostics, options);
}
```
<!-- context:end -->

## Connections
- [[dot-build_with()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[FaceSet_3]] - `references` [EXTRACTED]
- [[FaceSetOptions]] - `references` [EXTRACTED]
- [[Model_9]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[shared_ptr_11]] - `references` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151