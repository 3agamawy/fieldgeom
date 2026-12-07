---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# std::uint32_t word()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::std::uint32_t word` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:144](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:144)

```cpp
FG_HD std::uint32_t word(const float* v) {
  std::uint32_t w;
  std::memcpy(&w, v, 4);
  return w;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86