---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Diagnostic Severity"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# inverse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.h]] · [include/fieldgeom/core/vec.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:58)

```cpp
constexpr Frame3 inverse(const Frame3& f) {
  return {{-dot(f.origin, f.x), -dot(f.origin, f.y), -dot(f.origin, f.z)},
          {f.x.x, f.y.x, f.z.x},
          {f.x.y, f.y.y, f.z.y},
          {f.x.z, f.y.z, f.z.z}};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `calls` [INFERRED]
- [[Readerplacement_from_relationship()]] - `calls` [INFERRED]
- [[dot()_2]] - `calls` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity