---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# faces_by_kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.h]] · [include/fieldgeom/brep/check.h:51](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:51)

```cpp
  std::uint32_t unmeasured = 0;  // uses of an edge whose curve or surface is not an exact kind
  std::uint32_t faces_by_kind[kSurfaceKindCount] = {};
```
<!-- context:end -->

## Connections
- [[SolidCheck]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results