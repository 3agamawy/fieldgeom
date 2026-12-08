---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 91"
location: "L74"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_91
---

# inflate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:74)

```cpp
// Every coordinate widened by r >= 0 on both sides.
inline IVec3 inflate(const IVec3& a, double r) {
  const Interval e(-r, r);
  return {a.x + e, a.y + e, a.z + e};
}
```
<!-- context:end -->

## Connections
- [[dot-lower()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PatchFacenormal_near()]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[box_of()]] - `calls` [INFERRED]
- [[grown()_3]] - `calls` [INFERRED]
- [[hit_face()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[to_world()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_91