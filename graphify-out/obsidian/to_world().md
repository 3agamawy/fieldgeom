---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Vectors and Frames"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Vectors_and_Frames
---

# to_world()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:44](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:44)

```cpp
// A point given in the frame's coordinates, in world coordinates. As a transform: applies it.
constexpr Vec3 to_world(const Frame3& f, Vec3 local) {
  return f.origin + local.x * f.x + local.y * f.y + local.z * f.z;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[compose()]] - `calls` [EXTRACTED]
- [[extent_of()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Vectors_and_Frames