---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# .invalid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::invalid` · in [[interval.h]] · [include/fieldgeom/core/interval.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:33)

```cpp
  // What an operation outside its domain returns. Nothing is contained in it.
  static constexpr Interval invalid() {
    return {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()};
  }
```
<!-- context:end -->

## Connections
- [[Interval]] - `method` [EXTRACTED]
- [[operator-()]] - `calls` [EXTRACTED]
- [[range()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry