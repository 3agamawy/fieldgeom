---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 34"
location: "L28"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_34
---

# is_finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:28)

```cpp
inline bool is_finite(Vec3 a) {
  return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z);
}
```
<!-- context:end -->

## Connections
- [[Readerpoint3()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[grow()]] - `calls` [INFERRED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[spline_polyline()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_34