---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Community 322"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# .invalid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::invalid` · in [[interval.h]] · [include/fieldgeom/core/interval.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:35)

```cpp
  // What an operation outside its domain returns. Nothing is contained in it.
  static constexpr Interval invalid() {
    return {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
  }
```
<!-- context:end -->

## Connections
- [[Interval]] - `method` [EXTRACTED]
- [[range()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322