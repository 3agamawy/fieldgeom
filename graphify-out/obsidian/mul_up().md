---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# mul_up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:128)

```cpp
  static FG_IM R mul_up(R x, R y) {
    if (x == R(0) || y == R(0)) return R(0);
    if constexpr (sizeof(R) == 4) {
      return __fmul_ru(x, y);
    } else {
      return __dmul_ru(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-mul()]] - `calls` [EXTRACTED]
- [[dot-product()_1]] - `calls` [EXTRACTED]
- [[dot-up()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78