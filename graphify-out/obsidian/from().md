---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:63)

```cpp
inline Interval from(const Bounds<double>& b) { return {b.lo, b.hi}; }
```
<!-- context:end -->

## Connections
- [[Bounds]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()_1]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322