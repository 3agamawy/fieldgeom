---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 258"
location: "L56"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_258
---

# .size()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchSurface::size` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:56)

```cpp
  int size() const { return (du + 1) * (dv + 1); }
```
<!-- context:end -->

## Connections
- [[dot-leaves()]] - `calls` [EXTRACTED]
- [[dot-patches()]] - `calls` [EXTRACTED]
- [[PatchFacecut_into_leaves()]] - `calls` [INFERRED]
- [[PatchFacefinish()]] - `calls` [INFERRED]
- [[PatchFacegrow()]] - `calls` [INFERRED]
- [[PatchSurface]] - `method` [EXTRACTED]
- [[ask()]] - `calls` [INFERRED]
- [[least()_1]] - `calls` [INFERRED]
- [[point_at()_2]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_258