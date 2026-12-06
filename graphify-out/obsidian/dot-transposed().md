---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "B-rep Topology Types"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# .transposed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IAffine::transposed` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:116](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:116)

```cpp
  IVec3 transposed(const IVec3& v) const {
    return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
            m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
            m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
  }
```
<!-- context:end -->

## Connections
- [[IAffine]] - `method` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[leaf_eval()]] - `calls` [INFERRED]
- [[to_world()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types