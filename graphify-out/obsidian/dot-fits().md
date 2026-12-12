---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .fits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::fits` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:105](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:105)

```cpp
  static constexpr bool fits(std::uint64_t op_id, std::uint64_t parent_a, std::uint64_t parent_b) {
    return op_id <= kMaxOp && parent_a <= kMaxParent && parent_b <= kMaxParent;
  }
```
<!-- context:end -->

## Connections
- [[PatchId]] - `method` [EXTRACTED]
- [[uint64_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57