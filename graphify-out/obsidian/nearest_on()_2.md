---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# nearest_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:169](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:169)

```cpp
// The point of an edge nearest to p, whatever the edge's curve.
inline Nearest nearest_on(const FaceSet::Data& d, const PEdge& e, const Vec3& p) {
  return e.pieces == kNoIndex ? nearest_on(e.st, p) : nearest_on(d.curves[e.pieces], p);
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[Nearest_9]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [INFERRED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[near_of()_1]] - `calls` [INFERRED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_91