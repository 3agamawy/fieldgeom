---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L109"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_57
---

# .role()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::role` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:109](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:109)

```cpp
  constexpr SurfaceRole role() const {
    return static_cast<SurfaceRole>(bits >> (kOpBits + 2 * kParentBits));
  }
```
<!-- context:end -->

## Connections
- [[PatchId]] - `method` [EXTRACTED]
- [[Stockmove_of()]] - `calls` [INFERRED]
- [[Stockzone_of()]] - `calls` [INFERRED]
- [[SurfaceRole]] - `references` [EXTRACTED]
- [[compare()_3]] - `calls` [INFERRED]
- [[design_face_json()]] - `calls` [INFERRED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[same_face()]] - `calls` [INFERRED]
- [[write_text()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_57