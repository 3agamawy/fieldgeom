---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 120"
location: "L40"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_120
---

# .contains()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::contains` · in [[interval.h]] · [include/fieldgeom/core/interval.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:40)

```cpp
  constexpr bool contains(double x) const { return lo_ <= x && x <= hi_; }
```
<!-- context:end -->

## Connections
- [[dot-contains()_1]] - `calls` [INFERRED]
- [[dot-narrow()]] - `calls` [INFERRED]
- [[Interval]] - `method` [EXTRACTED]
- [[TEST()_6]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_120