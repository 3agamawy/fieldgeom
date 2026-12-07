---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L139"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_86
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:139](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:139)

```cpp
FG_HD float norm(V3 a) { return root(dot(a, a)); }
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-run()_2]] - `calls` [INFERRED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [INFERRED]
- [[TEST()]] - `calls` [INFERRED]
- [[TEST()_24]] - `calls` [INFERRED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[brute_nearest()]] - `calls` [INFERRED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[expect_honest()]] - `calls` [INFERRED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [INFERRED]
- [[random_direction()]] - `calls` [INFERRED]
- [[root()_1]] - `calls` [EXTRACTED]
- [[sample()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[to_segment()]] - `calls` [INFERRED]
- [[to_stand_in()]] - `calls` [INFERRED]
- [[travel()]] - `calls` [INFERRED]
- [[travel_at()]] - `calls` [INFERRED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_86