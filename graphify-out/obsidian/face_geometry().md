---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L158"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# face_geometry()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:158](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:158)

```cpp
FaceGeometry face_geometry(const compile::Program& program, PatchId patch) {
  FaceGeometry out;
  if (patch.none()) {
    out.why = "there is no face";
    return out;
  }
  for (std::uint32_t i = 0; i < program.leaves.size(); ++i) {
    const compile::Leaf& leaf = program.leaves[i];
    bool mine = false;
    std::uint32_t face = patch.face();
    if (leaf.from != nullptr) {
      // A solid whose faces are named after the pieces of a design: look the name up.
      for (std::uint32_t f = 0; f < leaf.from->size() && !mine; ++f) {
        if (compile::patch_of(leaf, f).bits == patch.bits) {
          mine = true;
          face = f;
        }
      }
    }
    if (!mine && compile::patch_of(leaf, face).bits == patch.bits) mine = true;
    if (!mine) continue;
    out.piece = true;
    out.leaf = i;
    out.face = face;
    out.surface = surface_of(program, leaf, face);
    out.found = out.surface.found;
    out.why = out.surface.why;
    return out;
  }
  out.why = "no piece of the shape has that face";
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-none()]] - `calls` [INFERRED]
- [[FaceGeometry]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[curvature()_2]] - `calls` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56