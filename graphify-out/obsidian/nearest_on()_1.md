---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# nearest_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:118)

```cpp
// The point of an edge nearest to p, whatever the edge's curve.
inline Nearest nearest_on(const FaceSet::Data& d, const PEdge& e, const Vec3& p) {
  return e.pieces == kNoIndex ? nearest_on(e.st, p) : nearest_on(d.curves[e.pieces], p);
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[Nearest_5]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[nearest_on()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader