---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L381"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# is_patch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:381](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:381)

```cpp
// Whether a part is a freeform face's. kPatches here and below is false only for solids without
// any: the GPU's code is faster without what those need, so it is there once with and once without.
template <bool kPatches>
FG_HD bool is_patch(std::uint32_t kind) {
  if constexpr (kPatches) {
    return kind == kPatch;
  } else {
    return false;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-use_stays()]] - `calls` [INFERRED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_5]] - `calls` [EXTRACTED]
- [[grow()_1]] - `calls` [INFERRED]
- [[uint32_t_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86