---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# .entire()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::entire` · in [[interval.h]] · [include/fieldgeom/core/interval.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:29)

```cpp
  static constexpr Interval entire() {
    return {-std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()};
  }
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Interval]] - `method` [EXTRACTED]
- [[evaluate_with()]] - `calls` [EXTRACTED]
- [[field_range()]] - `calls` [EXTRACTED]
- [[leaf_eval()]] - `calls` [EXTRACTED]
- [[leaf_range()]] - `calls` [EXTRACTED]
- [[operator-()]] - `calls` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers