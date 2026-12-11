---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# add_up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:99](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:99)

```cpp
  static FG_IM R add_up(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fadd_ru(x, y);
    } else {
      return __dadd_ru(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_11]] - `calls` [EXTRACTED]
- [[dot-up()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78