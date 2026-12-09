---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# Hit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:33)

```cpp
// What one face says about the point.
struct Hit {
  std::uint32_t face = 0;  // index into Data::faces
  double reach = 0.0;      // a lower bound of the distance to the face's box
  Foot foot;               // the nearest point of the whole surface
  Tri in = Tri::No;        // is it inside the face. Not asked when the surface is out of reach
  bool interior = false;   // may it be the nearest point of the face
  // The edges of the face that are within reach: Scratch::uses[first .. first+count), positions
  // in PFace::trim.
  std::uint32_t first = 0;
  std::uint32_t count = 0;
};
```
<!-- context:end -->

## Connections
- [[Foot_5]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[count_4]] - `defines` [EXTRACTED]
- [[face_11]] - `defines` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `references` [EXTRACTED]
- [[first_3]] - `defines` [EXTRACTED]
- [[foot_6]] - `defines` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[in_3]] - `defines` [EXTRACTED]
- [[interior]] - `defines` [EXTRACTED]
- [[reach_3]] - `defines` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17