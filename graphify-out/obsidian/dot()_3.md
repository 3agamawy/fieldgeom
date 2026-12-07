---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L134"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_86
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:134](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:134)

```cpp
FG_HD float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [INFERRED]
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-curve()_1]] - `calls` [INFERRED]
- [[dot-edge_entry()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [INFERRED]
- [[dot-out_of_reach()]] - `calls` [INFERRED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[TEST()]] - `calls` [INFERRED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[cross_pieces()]] - `calls` [INFERRED]
- [[crossings()]] - `calls` [INFERRED]
- [[edge_sign()]] - `calls` [INFERRED]
- [[face_box()]] - `calls` [INFERRED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[multiply()]] - `calls` [INFERRED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [EXTRACTED]
- [[odd()]] - `calls` [INFERRED]
- [[on_arc()]] - `calls` [INFERRED]
- [[on_path()]] - `calls` [INFERRED]
- [[on_stand_in()]] - `calls` [INFERRED]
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
- [[vertex_sign()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_86