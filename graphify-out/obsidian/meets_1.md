---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 328"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# meets

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:59)

```cpp
  // One per point. How many records met in its cell: 1 a face, 2 an edge, 3 or more a corner.
  std::vector<std::uint8_t> meets;
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328