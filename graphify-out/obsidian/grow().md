---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Vectors and Frames"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Vectors_and_Frames
---

# grow()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:30)

```cpp
void grow(Extent& e, Vec3 p) {
  if (!is_finite(p)) return;  // a placement far outside the range of numbers: never in a box
  if (!e.valid) {
    e.min = e.max = p;
    e.valid = true;
    return;
  }
  e.min = {std::min(e.min.x, p.x), std::min(e.min.y, p.y), std::min(e.min.z, p.z)};
  e.max = {std::max(e.max.x, p.x), std::max(e.max.y, p.y), std::max(e.max.z, p.z)};
}
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[extent_of()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[merge()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Vectors_and_Frames