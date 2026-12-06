---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 62"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_62
---

# Surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Surface` · in [[model.h]] · [include/fieldgeom/brep/model.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h:62)

```cpp
struct Surface {
  SurfaceKind kind = SurfaceKind::Unsupported;
  Frame3 frame;
  // Cylinder, sphere: {r}. Cone: {r, half angle}. Torus: {R, r}.
  std::array<double, 4> params{};
  SourceRef source;
  // For a surface that is not evaluated: a box that holds the whole surface, when the importer
  // could establish one. A B-spline surface lies inside the box of its control points as long
  // as every weight is positive. Without a box nothing says how far the surface reaches.
  bool boxed = false;
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[SurfaceKind]] - `references` [EXTRACTED]
- [[array_3]] - `references` [EXTRACTED]
- [[box_7]] - `defines` [EXTRACTED]
- [[boxed_1]] - `defines` [EXTRACTED]
- [[distance_to()]] - `references` [EXTRACTED]
- [[frame_5]] - `defines` [EXTRACTED]
- [[kind_10]] - `defines` [EXTRACTED]
- [[model.h]] - `contains` [EXTRACTED]
- [[params_4]] - `defines` [EXTRACTED]
- [[source_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_62