---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .op_id()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::op_id` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:112)

```cpp
  constexpr std::uint64_t op_id() const { return (bits >> (2 * kParentBits)) & kMaxOp; }
```
<!-- context:end -->

## Connections
- [[dot-node()_1]] - `calls` [EXTRACTED]
- [[PatchId]] - `method` [EXTRACTED]
- [[Stockmove_of()]] - `calls` [INFERRED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[uint64_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57