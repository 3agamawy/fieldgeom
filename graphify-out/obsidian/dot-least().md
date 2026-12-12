---
source_file: "include/fieldgeom/core/interval_math.h"
type: "code"
community: "Community 95"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IntervalMath::least` · in [[interval_math.h]] · [include/fieldgeom/core/interval_math.h:181](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval_math.h:181)

```cpp
  static FG_IM R least(R a, R b, R c, R d) { return smaller(smaller(a, b), smaller(c, d)); }
```
<!-- context:end -->

## Connections
- [[dot-div()]] - `calls` [EXTRACTED]
- [[dot-mul()]] - `calls` [EXTRACTED]
- [[dot-smaller()]] - `calls` [EXTRACTED]
- [[FG_IM]] - `references` [EXTRACTED]
- [[IntervalMath]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95