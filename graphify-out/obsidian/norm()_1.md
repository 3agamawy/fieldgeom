---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 154"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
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
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[make_frame()]] - `calls` [INFERRED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154