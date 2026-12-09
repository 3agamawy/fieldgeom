---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 17"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# nearest_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:182](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:182)

```cpp
// The point of an edge nearest to p, whatever the edge's curve.
inline Nearest nearest_on(const FaceSet::Data& d, const PEdge& e, const Vec3& p) {
  return e.pieces == kNoIndex ? nearest_on(e.st, p) : nearest_on(d.curves[e.pieces], p);
}
```
<!-- context:end -->

## Connections
- [[Data_2]] - `references` [EXTRACTED]
- [[Nearest_5]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [INFERRED]
- [[near_of()]] - `calls` [INFERRED]
- [[nearest_on()_1]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_17