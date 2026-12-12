---
source_file: "include/fieldgeom/brep/brick_math.h"
type: "code"
community: "Community 140"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# cross()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_math.h]] · [include/fieldgeom/brep/brick_math.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_math.h:28)

```cpp
FG_HD V3 cross(V3 a, V3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140