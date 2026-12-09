---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 320"
location: "L135"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# SurfaceCloud

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::SurfaceCloud` · in [[scene_support.h]] · [tests/scene_support.h:135](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:135)

```cpp
// Points of the surface of the graph's shape. Every primitive's surface is sampled on a grid; a
// sample is kept when the plain field changes sign across it, which means it is on the surface of
// the whole shape and not buried in, or cut away by, another part. Samples on edges may be
// dropped. `cover`: every kept region has a sample within this distance. A plane is sampled on a
// square of side 2 * plane_reach around the point of it nearest its own origin.
struct SurfaceCloud {
  std::vector<Vec3> points;
  double cover = 0.0;
  bool grown = false;  // true when an Offset is in the graph: the cloud is then not the surface
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[cover_1]] - `defines` [EXTRACTED]
- [[grown_2]] - `defines` [EXTRACTED]
- [[nearest()_2]] - `references` [EXTRACTED]
- [[points_12]] - `defines` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `references` [EXTRACTED]
- [[vector_87]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320