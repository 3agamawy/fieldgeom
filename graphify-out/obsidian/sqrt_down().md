---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# sqrt_down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:150](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:150)

```cpp
  static FG_IM R sqrt_down(R x) {
    if constexpr (sizeof(R) == 4) {
      return __fsqrt_rd(x);
    } else {
      return __dsqrt_rd(x);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-down()]] - `calls` [EXTRACTED]
- [[dot-sqrt()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78