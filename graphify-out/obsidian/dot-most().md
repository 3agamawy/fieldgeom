---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .most()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::most` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:182](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:182)

```cpp
  static FG_IM R most(R a, R b, R c, R d) { return larger(larger(a, b), larger(c, d)); }
```
<!-- context:end -->

## Connections
- [[dot-div()]] - `calls` [EXTRACTED]
- [[dot-larger()]] - `calls` [EXTRACTED]
- [[dot-mul()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95