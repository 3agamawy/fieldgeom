---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# kMaxParent

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:86)

```cpp
  static constexpr std::uint64_t kMaxOp = (std::uint64_t{1} << kOpBits) - 1;          // 1,048,575
  static constexpr std::uint64_t kMaxParent = (std::uint64_t{1} << kParentBits) - 1;  // 262,143
```
<!-- context:end -->

## Connections
- [[PatchId]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57