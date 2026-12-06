---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# local()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:15)

```cpp
// A point in the frame's own coordinates. The frame is taken to be orthonormal, which the
// reader's frames are to within rounding (FaceSet covers that rounding in its bound).
IVec3 local(const Frame3& f, const IVec3& p) {
  const IVec3 d = p - IVec3(f.origin);
  return {dot(d, IVec3(f.x)), dot(d, IVec3(f.y)), dot(d, IVec3(f.z))};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[foot()]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[nearest_on_line()]] - `calls` [EXTRACTED]
- [[normal_at()]] - `calls` [EXTRACTED]
- [[ray_hits()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity