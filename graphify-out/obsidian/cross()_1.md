---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Vectors and Frames"
location: "L24"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Vectors_and_Frames
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:24)

```cpp
constexpr Vec3 cross(Vec3 a, Vec3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
```
<!-- context:end -->

## Connections
- [[dot-Ring()]] - `calls` [INFERRED]
- [[Readercurve()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Vectors_and_Frames