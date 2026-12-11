---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# in

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:38)

```cpp
  double reach = 0.0;      // a lower bound of the distance to the face's box
  Foot foot;               // the nearest point of the whole surface
  Tri in = Tri::No;        // is it inside the face. Not asked when the surface is out of reach
```
<!-- context:end -->

## Connections
- [[Hit]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17