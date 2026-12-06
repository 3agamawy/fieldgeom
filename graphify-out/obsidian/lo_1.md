---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# lo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:35)

```cpp
  std::uint32_t face = 0;  // index into Data::faces
  double reach = 0.0;      // a lower bound of the distance to the face's box
  double lo = kInf;        // the distance to the face lies in [lo, hi]
```
<!-- context:end -->

## Connections
- [[Hit]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity