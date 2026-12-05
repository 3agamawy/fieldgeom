---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Topology Checks"
location: "L27"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Topology_Checks
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:27)

```cpp
inline double norm(Vec3 a) { return std::sqrt(dot(a, a)); }
```
<!-- context:end -->

## Connections
- [[Readercurve()]] - `calls` [INFERRED]
- [[Readerset_range()]] - `calls` [INFERRED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[check()]] - `calls` [INFERRED]
- [[cut()]] - `calls` [INFERRED]
- [[distance_to()]] - `calls` [INFERRED]
- [[distance_to_chord()]] - `calls` [INFERRED]
- [[distance_to_segment()]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[is_closed()]] - `calls` [INFERRED]
- [[length_of()]] - `calls` [INFERRED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]
- [[view_model_json()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Topology_Checks