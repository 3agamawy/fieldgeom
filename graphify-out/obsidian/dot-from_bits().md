---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# .from_bits()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::PatchId::from_bits` · in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:100)

```cpp
  static constexpr PatchId from_bits(std::uint64_t bits) {
    PatchId p;
    p.bits = bits;
    return p;
  }
```
<!-- context:end -->

## Connections
- [[PatchId]] - `method` [EXTRACTED]
- [[corners()]] - `calls` [EXTRACTED]
- [[patch_from_text()]] - `calls` [EXTRACTED]
- [[uint64_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57