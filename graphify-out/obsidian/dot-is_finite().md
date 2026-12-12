---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 246"
location: "L30"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_246
---

# .is_finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Box3::is_finite` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:30)

```cpp
  constexpr bool is_finite() const {
    const double inf = std::numeric_limits<double>::infinity();
    return lo.x > -inf && lo.y > -inf && lo.z > -inf && hi.x < inf && hi.y < inf && hi.z < inf;
  }
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[dot-world_box()]] - `calls` [INFERRED]
- [[Box3]] - `method` [EXTRACTED]
- [[away_from()]] - `calls` [INFERRED]
- [[cell_size()]] - `calls` [INFERRED]
- [[dfm()]] - `calls` [INFERRED]
- [[digest_of()]] - `calls` [INFERRED]
- [[direct_view()]] - `calls` [INFERRED]
- [[dirty_boxes()]] - `calls` [INFERRED]
- [[edge_box()]] - `calls` [INFERRED]
- [[extract()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[possible()]] - `calls` [INFERRED]
- [[probe_model()]] - `calls` [INFERRED]
- [[refill()_1]] - `calls` [INFERRED]
- [[surface_cells()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_246