---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 213"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_213
---

# .linear()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IAffine::linear` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:111)

```cpp
  IVec3 linear(const IVec3& v) const {
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
  }
```
<!-- context:end -->

## Connections
- [[dot-apply()_1]] - `calls` [EXTRACTED]
- [[IAffine]] - `method` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[then()]] - `calls` [INFERRED]
- [[world_to_frame()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_213