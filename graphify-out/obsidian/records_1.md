---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 328"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# records

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.h]] · [include/fieldgeom/mesh/export.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:57)

```cpp
  std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise seen from outside
  std::vector<PatchId> records;          // one per triangle: the face it belongs to
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328