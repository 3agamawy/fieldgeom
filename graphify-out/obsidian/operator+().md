---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "B-rep Topology Types"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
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

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types