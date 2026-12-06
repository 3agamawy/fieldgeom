---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Hit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:32)

```cpp
// What one face says about the point.
struct Hit {
  std::uint32_t face = 0;  // index into Data::faces
  double reach = 0.0;      // a lower bound of the distance to the face's box
  double lo = kInf;        // the distance to the face lies in [lo, hi]
  double hi = kInf;
  Foot foot;              // the nearest point of the whole surface
  Tri in = Tri::No;       // is it inside the face
  bool interior = false;  // may it be the nearest point of the face
};
```
<!-- context:end -->

## Connections
- [[Foot_2]] - `references` [EXTRACTED]
- [[Scratch_2]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[face_3]] - `defines` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_3]] - `defines` [EXTRACTED]
- [[hi_1]] - `defines` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[in]] - `defines` [EXTRACTED]
- [[interior]] - `defines` [EXTRACTED]
- [[lo_1]] - `defines` [EXTRACTED]
- [[reach_1]] - `defines` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity