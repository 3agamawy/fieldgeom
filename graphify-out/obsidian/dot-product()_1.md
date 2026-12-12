---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::product` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:178](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:178)

```cpp
  static FG_IM R product(R x, R y) { return (x == R(0) || y == R(0)) ? R(0) : x * y; }
```
<!-- context:end -->

## Connections
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]
- [[mul_down()]] - `calls` [EXTRACTED]
- [[mul_up()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95