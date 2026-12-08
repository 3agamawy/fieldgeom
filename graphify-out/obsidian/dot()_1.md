---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 12"
location: "L140"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_12
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:140)

```cpp
FG_HD float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-face()_2]] - `calls` [INFERRED]
- [[dot-find_crossings()]] - `calls` [INFERRED]
- [[dot-leaf()]] - `calls` [INFERRED]
- [[dot-look()]] - `calls` [INFERRED]
- [[dot-make_triangles()]] - `calls` [INFERRED]
- [[dot-normal_of()]] - `calls` [INFERRED]
- [[dot-place_corners()]] - `calls` [INFERRED]
- [[dot-surface()_3]] - `calls` [INFERRED]
- [[dot-turned()]] - `calls` [INFERRED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[V3]] - `references` [EXTRACTED]
- [[along()]] - `calls` [INFERRED]
- [[ask()_1]] - `calls` [INFERRED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cross_pieces()]] - `calls` [INFERRED]
- [[crossings()_1]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[in_frame()]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [INFERRED]
- [[multiply()]] - `calls` [INFERRED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [INFERRED]
- [[on_arc()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]
- [[on_stand_in()]] - `calls` [INFERRED]
- [[own_frame()]] - `calls` [INFERRED]
- [[placed()_1]] - `calls` [INFERRED]
- [[prepare_torus()]] - `calls` [INFERRED]
- [[radial()_1]] - `calls` [EXTRACTED]
- [[read_ends()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[side_by_nearest()]] - `calls` [INFERRED]
- [[to_frame()]] - `calls` [INFERRED]
- [[to_segment()]] - `calls` [INFERRED]
- [[to_stand_in()]] - `calls` [INFERRED]
- [[torus_along_ring()]] - `calls` [INFERRED]
- [[torus_to_ring()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_12