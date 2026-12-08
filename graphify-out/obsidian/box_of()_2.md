---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 91"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# box_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:34)

```cpp
Box3 box_of(const Control* c, std::size_t size, double grow) {
  Box3 b{{kInf, kInf, kInf}, {-kInf, -kInf, -kInf}};
  for (std::size_t i = 0; i < size; ++i) {
    const Vec3 q = patch::place(c[i]);
    b.lo = {std::min(b.lo.x, q.x), std::min(b.lo.y, q.y), std::min(b.lo.z, q.z)};
    b.hi = {std::max(b.hi.x, q.x), std::max(b.hi.y, q.y), std::max(b.hi.z, q.z)};
  }
  const Vec3 by{grow, grow, grow};
  return {b.lo - by, b.hi + by};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[PatchFacebuild()]] - `calls` [EXTRACTED]
- [[PatchFacegrow()]] - `calls` [EXTRACTED]
- [[edge_box()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[size_t_16]] - `references` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_91