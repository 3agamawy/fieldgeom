---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# sub_up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:113](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:113)

```cpp
  static FG_IM R sub_up(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fsub_ru(x, y);
    } else {
      return __dsub_ru(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-sub()]] - `calls` [EXTRACTED]
- [[dot-up()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78