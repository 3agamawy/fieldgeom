---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Importer Registry Tests"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# is_finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:28)

```cpp
inline bool is_finite(Vec3 a) {
  return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[make_frame()_1]] - `calls` [INFERRED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests