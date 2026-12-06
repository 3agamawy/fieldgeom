---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 158"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# SliceRequest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::SliceRequest` · in [[query.h]] · [include/fieldgeom/query/query.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:41)

```cpp
// A planar cut through the field: nx by ny points on a rectangle of width by height millimetres,
// centred on the plane's origin, with its sides along the plane's x and y axes.
struct SliceRequest {
  Frame3 plane;
  double width = 0.0;
  double height = 0.0;
  std::uint32_t nx = 0;  // points along x, at least 2
  std::uint32_t ny = 0;  // points along y, at least 2
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Slice]] - `references` [EXTRACTED]
- [[height]] - `defines` [EXTRACTED]
- [[nx]] - `defines` [EXTRACTED]
- [[ny]] - `defines` [EXTRACTED]
- [[plane_3]] - `defines` [EXTRACTED]
- [[query.h]] - `contains` [EXTRACTED]
- [[slice()]] - `references` [EXTRACTED]
- [[slice_points()]] - `references` [EXTRACTED]
- [[uint32_t_10]] - `references` [EXTRACTED]
- [[width]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158