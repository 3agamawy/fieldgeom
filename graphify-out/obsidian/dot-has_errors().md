---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Expected Edge Data"
location: "L57"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Edge_Data
---

# .has_errors()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Diagnostics::has_errors` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:57)

```cpp
  bool has_errors() const noexcept { return total(Severity::Error) != 0; }
```
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `method` [EXTRACTED]
- [[TEST()]] - `calls` [INFERRED]
- [[TEST()_15]] - `calls` [INFERRED]
- [[TEST_P()]] - `calls` [INFERRED]
- [[features()]] - `calls` [INFERRED]
- [[inspect()]] - `calls` [INFERRED]
- [[probe()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Edge_Data