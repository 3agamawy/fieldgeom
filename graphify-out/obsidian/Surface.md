---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "B-rep Model Geometry"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Model_Geometry
---

# Surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Surface` · in [[model.h]] · [include/fieldgeom/brep/model.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:61)

```cpp
struct Surface {
  SurfaceKind kind = SurfaceKind::Unsupported;
  Frame3 frame;
  // Cylinder, sphere: {r}. Cone: {r, half angle}. Torus: {R, r}.
  std::array<double, 4> params{};
  SourceRef source;
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[array]] - `references` [EXTRACTED]
- [[distance_to()]] - `references` [EXTRACTED]
- [[frame_1]] - `defines` [EXTRACTED]
- [[kind_1]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[params_1]] - `defines` [EXTRACTED]
- [[source_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Model_Geometry