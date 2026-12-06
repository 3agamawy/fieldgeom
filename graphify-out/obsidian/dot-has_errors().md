---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Fuzz Test"
location: "L57"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fuzz_Test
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
- [[TEST()_21]] - `calls` [INFERRED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[TEST_P()_1]] - `calls` [INFERRED]
- [[inspect()]] - `calls` [INFERRED]
- [[probe()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fuzz_Test