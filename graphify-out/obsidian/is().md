---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# is()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:64)

```cpp
// Is the interval exactly this one number?
constexpr bool is(const Interval& a, double x) { return a.lo() == x && a.hi() == x; }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan