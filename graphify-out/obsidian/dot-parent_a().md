---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .parent_a()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::parent_a` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:113](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:113)

```cpp
  constexpr std::uint32_t parent_a() const {
    return static_cast<std::uint32_t>((bits >> kParentBits) & kMaxParent);
  }
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [EXTRACTED]
- [[PatchId]] - `method` [EXTRACTED]
- [[Stockzone_of()]] - `calls` [INFERRED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[uint32_t_101]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57