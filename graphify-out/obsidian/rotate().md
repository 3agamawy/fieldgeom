---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 154"
location: "L53"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_154
---

# rotate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:53)

```cpp
// Rotates a direction, without the translation.
constexpr Vec3 rotate(const Frame3& f, Vec3 v) { return v.x * f.x + v.y * f.y + v.z * f.z; }
```
<!-- context:end -->

## Connections
- [[dot-axis()]] - `calls` [INFERRED]
- [[dot-beats()]] - `calls` [INFERRED]
- [[dot-beats_ring()]] - `calls` [INFERRED]
- [[dot-feet_of()]] - `calls` [INFERRED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[collect()]] - `calls` [INFERRED]
- [[compose()]] - `calls` [EXTRACTED]
- [[prepare_torus()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_154