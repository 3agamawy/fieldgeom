---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:64)

```cpp
constexpr Bounds<double> ends(const Interval& a) { return {a.lo(), a.hi()}; }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Bounds]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()_1]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322