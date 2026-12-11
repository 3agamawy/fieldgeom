---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# mul_down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:120](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:120)

```cpp
  static FG_IM R mul_down(R x, R y) {
    if (x == R(0) || y == R(0)) return R(0);
    if constexpr (sizeof(R) == 4) {
      return __fmul_rd(x, y);
    } else {
      return __dmul_rd(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-down()]] - `calls` [EXTRACTED]
- [[dot-mul()]] - `calls` [EXTRACTED]
- [[dot-product()_1]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78