---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# is()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:66)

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
- [[operator-()_1]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322