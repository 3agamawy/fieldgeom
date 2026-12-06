---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 58"
location: "L64"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_58
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:64)

```cpp
inline Interval dot(const IVec3& a, const IVec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[edge_sign()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[half_space()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [INFERRED]
- [[nearest()_1]] - `calls` [INFERRED]
- [[nearest_face()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]
- [[plane_foot()]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [INFERRED]
- [[prepare_torus()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[to_boundary()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[vertex_sign()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_58