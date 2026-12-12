---
source_file: "include/fieldgeom/mesh/export.h"
type: "code"
community: "Community 428"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_428
---

# Crease

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Crease` · in [[export.h]] · [include/fieldgeom/mesh/export.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/export.h:118)

```cpp
// Every pair of faces that meet, with what was found along their edge.
struct Crease {
  PatchId a;  // a.bits < b.bits
  PatchId b;
  CreaseKind kind = CreaseKind::Smooth;
  double least_angle = 0.0;  // degrees
  double most_angle = 0.0;
  std::uint32_t points = 0;
  Vec3 at;  // one of its points
};
```
<!-- context:end -->

## Connections
- [[CreaseKind]] - `references` [EXTRACTED]
- [[Creases]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[a_13]] - `defines` [EXTRACTED]
- [[at_30]] - `defines` [EXTRACTED]
- [[b_12]] - `defines` [EXTRACTED]
- [[export.h]] - `contains` [EXTRACTED]
- [[kind_36]] - `defines` [EXTRACTED]
- [[least_angle]] - `defines` [EXTRACTED]
- [[most_angle]] - `defines` [EXTRACTED]
- [[points_28]] - `defines` [EXTRACTED]
- [[uint32_t_90]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_428