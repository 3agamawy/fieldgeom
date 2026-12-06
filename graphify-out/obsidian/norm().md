---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 119"
location: "L69"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_119
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:69)

```cpp
inline Interval norm(const IVec3& a) { return sqrt(sqr_norm(a)); }
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [INFERRED]
- [[FaceSetbuild()]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[TEST()_7]] - `calls` [INFERRED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[brute_nearest()]] - `calls` [INFERRED]
- [[changes_sign_near()]] - `calls` [INFERRED]
- [[direction()]] - `calls` [EXTRACTED]
- [[ends_of()]] - `calls` [INFERRED]
- [[evaluate_with()]] - `calls` [INFERRED]
- [[expect_foot()]] - `calls` [INFERRED]
- [[expect_nearest()]] - `calls` [INFERRED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [INFERRED]
- [[implicit()]] - `calls` [INFERRED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [INFERRED]
- [[nearest_on_ellipse()]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [INFERRED]
- [[random_direction()]] - `calls` [INFERRED]
- [[sqr_norm()]] - `calls` [EXTRACTED]
- [[sqrt()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[to_boundary()]] - `calls` [INFERRED]
- [[to_world()]] - `calls` [INFERRED]
- [[travel()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_119