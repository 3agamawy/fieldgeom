---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# face_exists()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:48)

```cpp
// A cap of a cone that has shrunk to a tip keeps its number and is never reported: it is no
// surface. The sizes of a cone are (radius at z-, radius at z+, height).
bool face_exists(const compile::Leaf& leaf, std::uint32_t face) {
  if (leaf.kind != compile::LeafKind::Cone || face == 0) {
    return true;
  }
  return leaf.params[face - 1] > 0.0;
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[Leaf_3]] - `references` [EXTRACTED]
- [[coverage()]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds