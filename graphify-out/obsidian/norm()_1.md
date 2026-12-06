---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Importer Registry Tests"
location: "L27"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Importer_Registry_Tests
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
- [[Readerset_range()]] - `calls` [INFERRED]
- [[TEST()_9]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[check()_1]] - `calls` [INFERRED]
- [[distance_to()]] - `calls` [INFERRED]
- [[distance_to_segment()]] - `calls` [INFERRED]
- [[dot()_2]] - `calls` [EXTRACTED]
- [[length_of()]] - `calls` [INFERRED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Importer_Registry_Tests