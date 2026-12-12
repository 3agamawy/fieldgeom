---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 116"
location: "L36"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_116
---

# is_finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:36)

```cpp
inline bool is_finite(Vec3 a) {
  return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z);
}
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_points()]] - `calls` [INFERRED]
- [[curvature()_2]] - `calls` [INFERRED]
- [[edge_box()]] - `calls` [INFERRED]
- [[export_mesh()]] - `calls` [INFERRED]
- [[foot_on()_1]] - `calls` [INFERRED]
- [[from_spline()]] - `calls` [INFERRED]
- [[make_frame()]] - `calls` [INFERRED]
- [[nearest()_2]] - `calls` [INFERRED]
- [[plan_edit()]] - `calls` [INFERRED]
- [[profile_of()]] - `calls` [INFERRED]
- [[refuse()_2]] - `calls` [INFERRED]
- [[valid()_1]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_116