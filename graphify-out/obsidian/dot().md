---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Fixture Solid Builders"
location: "L64"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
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
- [[cross_edge()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[local()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders