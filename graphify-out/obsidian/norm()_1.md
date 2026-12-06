---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 34"
location: "L27"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_34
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
- [[TEST()_14]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[check()_2]] - `calls` [INFERRED]
- [[distance_to()]] - `calls` [INFERRED]
- [[distance_to_segment()]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[length_of()]] - `calls` [INFERRED]
- [[make_frame()]] - `calls` [INFERRED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_34