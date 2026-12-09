---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 318"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# known

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:100)

```cpp
  // Sphere: where the arcs of the trim test end. Torus: the same, for a face that is no
  // rectangle in the two angles. Empty on a torus: the face is that rectangle.
  std::vector<KnownPoint> known;
```
<!-- context:end -->

## Connections
- [[PFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318