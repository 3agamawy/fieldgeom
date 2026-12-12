---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 434"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_434
---

# EdgePoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::EdgePoint` · in [[export.h]] · [include/fieldgeom/mesh/export.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:45)

```cpp
// A corner that lies where two faces meet.
struct EdgePoint {
  std::uint32_t point = 0;  // index into ExportMesh::points
  PatchId a;
  PatchId b;
  Vec3 normal_a;  // of length 1, out of the material, of face a at the point
  Vec3 normal_b;
};
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_12]] - `defines` [EXTRACTED]
- [[b_11]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[normal_a]] - `defines` [EXTRACTED]
- [[normal_b]] - `defines` [EXTRACTED]
- [[point_17]] - `defines` [EXTRACTED]
- [[uint32_t_90]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_434