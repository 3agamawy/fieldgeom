---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# face_count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:35)

```cpp
std::uint32_t face_count(const compile::Program& program, const compile::Leaf& leaf) {
  if (is_primitive(leaf.kind)) {
    return static_cast<std::uint32_t>(prim::face_count(shape_of(leaf.kind)));
  }
  if (leaf.kind == compile::LeafKind::FaceSet && leaf.resource < program.face_sets.size() &&
      program.face_sets[leaf.resource] != nullptr) {
    return program.face_sets[leaf.resource]->info().faces;
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[Leaf_3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[coverage()]] - `calls` [EXTRACTED]
- [[face_count()_1]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[is_primitive()_1]] - `calls` [EXTRACTED]
- [[sample_leaf()]] - `calls` [EXTRACTED]
- [[shape_of()]] - `calls` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds