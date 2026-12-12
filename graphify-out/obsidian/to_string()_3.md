---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 394"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_394
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:94)

```cpp
constexpr const char* to_string(CreaseKind k) {
  switch (k) {
    case CreaseKind::Smooth:
      return "smooth";
    case CreaseKind::Convex:
      return "convex";
    case CreaseKind::Concave:
      return "concave";
    case CreaseKind::Mixed:
      return "mixed";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[CreaseKind]] - `references` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_394