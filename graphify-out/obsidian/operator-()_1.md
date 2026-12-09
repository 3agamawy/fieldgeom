---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# operator-()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:67)

```cpp
constexpr Interval operator-(const Interval& a) { return {-a.hi(), -a.lo()}; }
```
<!-- context:end -->

## Connections
- [[dot-Interval()]] - `calls` [EXTRACTED]
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-invalid()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[down()]] - `calls` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[is()]] - `calls` [EXTRACTED]
- [[product()]] - `calls` [EXTRACTED]
- [[up()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322