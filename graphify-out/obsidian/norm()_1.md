---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 95"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:66)

```cpp
inline Interval norm(const IVec3& a) { return sqrt(sqr_norm(a)); }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[changes_sign_near()]] - `calls` [INFERRED]
- [[direction()]] - `calls` [EXTRACTED]
- [[evaluate_with()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[sqr_norm()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[to_world()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_95