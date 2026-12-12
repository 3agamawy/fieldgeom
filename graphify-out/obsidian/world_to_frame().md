---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 251"
location: "L126"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# world_to_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:126](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:126)

```cpp
// The map "world to the frame's own coordinates", exactly as the frame's numbers state it:
// p -> (dot(p - origin, x), dot(p - origin, y), dot(p - origin, z)). The same as to_local().
inline IAffine world_to_frame(const Frame3& f) {
  IAffine a;
  const Vec3 axes[3] = {f.x, f.y, f.z};
  for (int i = 0; i < 3; ++i) {
    a.m[i][0] = axes[i].x;
    a.m[i][1] = axes[i].y;
    a.m[i][2] = axes[i].z;
  }
  a.c = -a.linear(IVec3(f.origin));
  return a;
}
```
<!-- context:end -->

## Connections
- [[dot-IVec3()]] - `calls` [EXTRACTED]
- [[dot-linear()_2]] - `calls` [INFERRED]
- [[dot-transform_of()]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Framesadd()]] - `calls` [INFERRED]
- [[IAffine]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251