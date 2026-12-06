---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Diagnostics Counts"
location: "L57"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Diagnostics_Counts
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
- [[TEST()_19]] - `calls` [INFERRED]
- [[TEST_P()_1]] - `calls` [INFERRED]
- [[inspect()]] - `calls` [INFERRED]
- [[probe()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Diagnostics_Counts