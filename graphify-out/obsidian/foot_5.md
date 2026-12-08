---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# foot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:36)

```cpp
  std::uint32_t face = 0;  // index into Data::faces
  double reach = 0.0;      // a lower bound of the distance to the face's box
  Foot foot;               // the nearest point of the whole surface
```
<!-- context:end -->

## Connections
- [[FaceSetin_trim()]] - `calls` [EXTRACTED]
- [[Hit]] - `defines` [EXTRACTED]
- [[by_rays()]] - `calls` [EXTRACTED]
- [[cusp_side()]] - `calls` [INFERRED]
- [[hit_face()]] - `calls` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_17