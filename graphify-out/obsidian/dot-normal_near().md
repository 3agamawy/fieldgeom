---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 155"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# .normal_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::normal_near` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:136)

```cpp
  // The surface's normal next to a point of the face or of its boundary, with everything it may
  // be when that point is only known to within `off`. False when there is none.
  bool normal_near(const Vec3& x, double off, IVec3& normal) const;
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155