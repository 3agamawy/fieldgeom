---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# .is_valid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IVec3::is_valid` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:53)

```cpp
  constexpr bool is_valid() const { return x.is_valid() && y.is_valid() && z.is_valid(); }
```
<!-- context:end -->

## Connections
- [[dot-is_valid()_1]] - `calls` [INFERRED]
- [[IVec3]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers