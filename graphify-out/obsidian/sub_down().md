---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# sub_down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:106)

```cpp
  static FG_IM R sub_down(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fsub_rd(x, y);
    } else {
      return __dsub_rd(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-down()]] - `calls` [EXTRACTED]
- [[dot-sub()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95