---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .parent_b()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::parent_b` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:116](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:116)

```cpp
  constexpr std::uint32_t parent_b() const { return static_cast<std::uint32_t>(bits & kMaxParent); }
```
<!-- context:end -->

## Connections
- [[dot-instance()]] - `calls` [EXTRACTED]
- [[PatchId]] - `method` [EXTRACTED]
- [[Stockmove_of()]] - `calls` [INFERRED]
- [[Stockzone_of()]] - `calls` [INFERRED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[uint32_t_101]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57