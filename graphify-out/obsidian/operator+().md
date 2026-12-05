---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Vectors and Frames"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Vectors_and_Frames
---

# operator+()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:17](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:17)

```cpp
constexpr Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Vectors_and_Frames