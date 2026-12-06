---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Fixture Solid Builders"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# sqr_norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:68)

```cpp
inline Interval sqr_norm(const IVec3& a) { return sqr(a.x) + sqr(a.y) + sqr(a.z); }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[in_sphere()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[norm()]] - `calls` [EXTRACTED]
- [[plane_foot()]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders