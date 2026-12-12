---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# sqrt_up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:157](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:157)

```cpp
  static FG_IM R sqrt_up(R x) {
    if constexpr (sizeof(R) == 4) {
      return __fsqrt_ru(x);
    } else {
      return __dsqrt_ru(x);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-sqrt()]] - `calls` [EXTRACTED]
- [[dot-up()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95