---
source_file: "include/fieldgeom/core/interval.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L39"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Diagnostics_Test_Helpers
---

# .is_valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Interval::is_valid` · in [[interval.h]] · [include/fieldgeom/core/interval.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/interval.h:39)

```cpp
  constexpr bool is_valid() const { return lo_ <= hi_; }
```
<!-- context:end -->

## Connections
- [[dot-is_valid()]] - `calls` [INFERRED]
- [[Interval]] - `method` [EXTRACTED]
- [[expect_foot()]] - `calls` [INFERRED]
- [[expect_nearest()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Diagnostics_Test_Helpers