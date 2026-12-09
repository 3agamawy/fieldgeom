---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# box_distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:21)

```cpp
double box_distance(const Box3& b, const Vec3& p) {
  const double dx = std::max({b.lo.x - p.x, p.x - b.hi.x, 0.0});
  const double dy = std::max({b.lo.y - p.y, p.y - b.hi.y, 0.0});
  const double dz = std::max({b.lo.z - p.z, p.z - b.hi.z, 0.0});
  // Every step grows with its inputs, so a box inside another never gets a smaller value. The
  // factor takes off more than the rounding of those steps can add.
  return std::sqrt(dx * dx + dy * dy + dz * dz) * (1.0 - 1e-14);
}
```
<!-- context:end -->

## Connections
- [[dot-tip()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[FaceSetgaps_near()]] - `calls` [EXTRACTED]
- [[FaceSetunevaluated()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[apex_side()]] - `calls` [INFERRED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `calls` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]
- [[try_edges()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17