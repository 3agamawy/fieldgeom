---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 78"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_78
---

# div_down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:136)

```cpp
  static FG_IM R div_down(R x, R y) {
    if constexpr (sizeof(R) == 4) {
      return __fdiv_rd(x, y);
    } else {
      return __ddiv_rd(x, y);
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-div()]] - `calls` [EXTRACTED]
- [[dot-down()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[interval_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_78