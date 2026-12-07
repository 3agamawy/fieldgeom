---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:64)

```cpp
inline Interval dot(const IVec3& a, const IVec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan