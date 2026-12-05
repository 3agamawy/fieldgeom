---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Topology Checks"
location: "L23"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Topology_Checks
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:23)

```cpp
constexpr double dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[check()]] - `calls` [INFERRED]
- [[distance_to()]] - `calls` [INFERRED]
- [[distance_to_chord()]] - `calls` [INFERRED]
- [[distance_to_segment()]] - `calls` [INFERRED]
- [[inverse()_1]] - `calls` [EXTRACTED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[parameter_of()_1]] - `calls` [INFERRED]
- [[parameter_of()]] - `calls` [INFERRED]
- [[planar_area()]] - `calls` [INFERRED]
- [[to_local()]] - `calls` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Topology_Checks