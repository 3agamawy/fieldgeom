---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# interior

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:39)

```cpp
  Foot foot;              // the nearest point of the whole surface
  Tri in = Tri::No;       // is it inside the face
  bool interior = false;  // may it be the nearest point of the face
```
<!-- context:end -->

## Connections
- [[Hit]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan