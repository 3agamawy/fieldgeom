---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 9"
location: "L145"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_9
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:145](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:145)

```cpp
FG_HD float norm(V3 a) { return root(dot(a, a)); }
```
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `calls` [INFERRED]
- [[dot-add()_4]] - `calls` [INFERRED]
- [[dot-build()_2]] - `calls` [INFERRED]
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-find_crossings()]] - `calls` [INFERRED]
- [[dot-link()_1]] - `calls` [INFERRED]
- [[dot-make_triangles()]] - `calls` [INFERRED]
- [[dot-normal_of()]] - `calls` [INFERRED]
- [[dot-place_corners()]] - `calls` [INFERRED]
- [[dot-run()_2]] - `calls` [INFERRED]
- [[dot-upper()]] - `calls` [INFERRED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FaceSetbuild()]] - `calls` [INFERRED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[TEST()_3]] - `calls` [INFERRED]
- [[TEST()_25]] - `calls` [INFERRED]
- [[V3]] - `references` [EXTRACTED]
- [[along()_1]] - `calls` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[brute_nearest()]] - `calls` [INFERRED]
- [[chain_of()]] - `calls` [INFERRED]
- [[corners_of()]] - `calls` [INFERRED]
- [[dot()_4]] - `calls` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[expect_honest()]] - `calls` [INFERRED]
- [[extract()]] - `calls` [INFERRED]
- [[finish_radial()]] - `calls` [EXTRACTED]
- [[frame()]] - `calls` [INFERRED]
- [[from_axis()]] - `calls` [INFERRED]
- [[groups()]] - `calls` [INFERRED]
- [[grow()_3]] - `calls` [INFERRED]
- [[make_runs()]] - `calls` [INFERRED]
- [[motion_of()]] - `calls` [INFERRED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[own_frame()]] - `calls` [INFERRED]
- [[place_text()]] - `calls` [INFERRED]
- [[placed()_2]] - `calls` [INFERRED]
- [[pointers_of()]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [INFERRED]
- [[random_direction()]] - `calls` [INFERRED]
- [[reach_of()_1]] - `calls` [INFERRED]
- [[root()_1]] - `calls` [EXTRACTED]
- [[sample()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]
- [[set_origin()]] - `calls` [INFERRED]
- [[short_arc()]] - `calls` [INFERRED]
- [[stretch_box()]] - `calls` [INFERRED]
- [[to_segment()]] - `calls` [INFERRED]
- [[to_stand_in()]] - `calls` [INFERRED]
- [[travel()]] - `calls` [INFERRED]
- [[travel_at()]] - `calls` [INFERRED]
- [[unit()_2]] - `calls` [INFERRED]
- [[unit()_5]] - `calls` [INFERRED]
- [[view_model_json()]] - `calls` [INFERRED]
- [[vote()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_9