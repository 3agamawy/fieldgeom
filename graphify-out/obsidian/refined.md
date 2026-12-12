---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 328"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# refined

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:62)

```cpp
  // One per point. 1: the point lies on the own surface of every face it belongs to. 0: it was
  // placed from the tangent planes of the crossings alone, or was held inside its cell.
  std::vector<std::uint8_t> refined;
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328