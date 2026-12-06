---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Foot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:17)

```cpp
// A point of one face, as the formula for that face gives it. Each formula below is written so
// that its exact result is on the surface for ANY input: only how near it is depends on choosing
// the right face. Evaluated on intervals, `point` therefore always contains a surface point.
struct Foot {
  IVec3 point;
  Vec3 normal;  // outward unit normal of the face there
  std::uint32_t face = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-foot()]] - `references` [EXTRACTED]
- [[dot-offer()]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Nearest_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_foot()]] - `references` [EXTRACTED]
- [[capsule_foot()]] - `references` [EXTRACTED]
- [[cone_foot()]] - `references` [EXTRACTED]
- [[cylinder_foot()]] - `references` [EXTRACTED]
- [[face_9]] - `defines` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[normal_2]] - `defines` [EXTRACTED]
- [[plane_foot()]] - `references` [EXTRACTED]
- [[point_4]] - `defines` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[sphere_foot()]] - `references` [EXTRACTED]
- [[torus_foot()]] - `references` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders