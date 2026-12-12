---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 394"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_394
---

# CreasePoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::CreasePoint` · in [[export.h]] · [include/fieldgeom/mesh/export.h:108](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:108)

```cpp
struct CreasePoint {
  Vec3 point;
  PatchId a;
  PatchId b;
  double angle = 0.0;  // degrees between the two outward normals: 0 smooth, 90 a square edge
  CreaseKind kind = CreaseKind::Smooth;
  Vec3 along;  // of length 1: the direction of the edge there (zero where the faces are smooth)
};
```
<!-- context:end -->

## Connections
- [[CreaseKind]] - `references` [EXTRACTED]
- [[Creases]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_11]] - `defines` [EXTRACTED]
- [[along_3]] - `defines` [EXTRACTED]
- [[angle_3]] - `defines` [EXTRACTED]
- [[b_10]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[kind_34]] - `defines` [EXTRACTED]
- [[point_15]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_394