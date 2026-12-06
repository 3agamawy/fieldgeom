---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Assembly Reader"
location: "L65"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Assembly_Reader
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:65)

```cpp
inline IVec3 cross(const IVec3& a, const IVec3& b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[in_ruled()]] - `calls` [INFERRED]
- [[in_sphere()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[on_path()]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Assembly_Reader