---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# down()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:59)

```cpp
inline double down(double x) { return std::nextafter(x, -std::numeric_limits<double>::infinity()); }
```
<!-- context:end -->

## Connections
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()_1]] - `calls` [EXTRACTED]
- [[sqr()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322