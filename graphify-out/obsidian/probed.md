---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 121"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# probed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.h]] · [include/fieldgeom/mesh/surface.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:48)

```cpp
  double tolerance = 0.0;      // the one that was used, mm
  double smallest_cell = 0.0;  // mm. A wall or a gap thinner than this can be missing
  std::uint64_t probed = 0;    // different points of the drawn surface that were probed
```
<!-- context:end -->

## Connections
- [[Surface_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121