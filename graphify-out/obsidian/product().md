---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# product()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[interval.h]] · [include/fieldgeom/core/interval.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:62)

```cpp
// A product in which zero times infinity is zero, as it is for sets of real numbers.
inline double product(double x, double y) { return (x == 0.0 || y == 0.0) ? 0.0 : x * y; }
```
<!-- context:end -->

## Connections
- [[interval.h]] - `contains` [EXTRACTED]
- [[operator-()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan