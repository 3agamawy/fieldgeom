---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# operator+()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:59)

```cpp
inline IVec3 operator+(const IVec3& a, const IVec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan