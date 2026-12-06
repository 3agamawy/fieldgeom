---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# has_axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:29)

```cpp
// A primitive that is round about its own z axis: its faces can be cut into sectors.
bool has_axis(compile::LeafKind k) {
  return k == compile::LeafKind::Sphere || k == compile::LeafKind::Cylinder ||
         k == compile::LeafKind::Capsule || k == compile::LeafKind::Cone ||
         k == compile::LeafKind::Torus;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[LeafKind]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[sample_leaf()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds