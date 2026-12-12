---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 402"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_402
---

# within_mm

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:40)

```cpp
  double cell = 0.0;       // the side of a cell, mm. 0: the longest side of the shape's box / 96
  double within_mm = 0.0;  // above 0: the field may be asked with this allowance (the GPU)
```
<!-- context:end -->

## Connections
- [[ExportOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_402