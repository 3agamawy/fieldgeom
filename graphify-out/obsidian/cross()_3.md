---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L135"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_86
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:135](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:135)

```cpp
FG_HD V3 cross(V3 a, V3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-curve()_1]] - `calls` [INFERRED]
- [[dot-feet_of()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [INFERRED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[TEST()]] - `calls` [INFERRED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[grows_at()]] - `calls` [INFERRED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_sphere()]] - `calls` [INFERRED]
- [[left_of()]] - `calls` [INFERRED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[on_arc()]] - `calls` [INFERRED]
- [[on_stand_in()]] - `calls` [INFERRED]
- [[random_frame()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[side_by_nearest()]] - `calls` [INFERRED]
- [[to_stand_in()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_86