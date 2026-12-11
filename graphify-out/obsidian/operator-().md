---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# operator-()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:69)

```cpp
constexpr Interval operator-(const Interval& a) { return {-a.hi(), -a.lo()}; }
```
<!-- context:end -->

## Connections
- [[dot-Interval()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[ends()]] - `calls` [EXTRACTED]
- [[from()]] - `calls` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[is()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322