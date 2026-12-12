---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 12"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_12
---

# .contains()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IVec3::contains` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:54)

```cpp
  constexpr bool contains(Vec3 p) const {
    return x.contains(p.x) && y.contains(p.y) && z.contains(p.z);
  }
```
<!-- context:end -->

## Connections
- [[dot-contains()_2]] - `calls` [INFERRED]
- [[IVec3]] - `method` [EXTRACTED]
- [[TEST()_25]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_12