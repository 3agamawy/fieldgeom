---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 145"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# SurfaceOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::SurfaceOptions` · in [[surface.h]] · [include/fieldgeom/mesh/surface.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:26)

```cpp
struct SurfaceOptions {
  // How far the drawn surface may be from the true one, mm. 0: a four-thousandth of the diagonal
  // of the shape's box, as for the curved edges that `fg view` draws.
  double tolerance = 0.0;
  // The octree stops growing at this many cells. The surface then says so.
  std::uint32_t max_cells = 2'000'000;
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `references` [EXTRACTED]
- [[Builder_1]] - `references` [EXTRACTED]
- [[Enginesurface()]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[max_cells]] - `defines` [EXTRACTED]
- [[surface.h]] - `contains` [EXTRACTED]
- [[tolerance_2]] - `defines` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145