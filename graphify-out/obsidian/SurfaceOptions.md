---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 152"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_152
---

# SurfaceOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::SurfaceOptions` · in [[surface.h]] · [include/fieldgeom/mesh/surface.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:29)

```cpp
struct SurfaceOptions {
  // How far the drawn surface may be from the true one, mm. 0: a four-thousandth of the diagonal
  // of the shape's box, as for the curved edges that `fg view` draws.
  double tolerance = 0.0;
  // The octree stops growing at this many cells. The surface then says so.
  std::uint32_t max_cells = 2'000'000;
  // Given, it receives a picture after a round of a drawing that takes long enough to need one:
  // the first after `first_picture` seconds or more, the next ones at least `picture_every` apart.
  // The last round gives none: the finished surface follows. It does not depend on the pictures.
  std::function<void(Surface)> on_round;
  double first_picture = 1.0;
  double picture_every = 3.0;
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()_2]] - `references` [EXTRACTED]
- [[Builder]] - `references` [EXTRACTED]
- [[Enginesurface()]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[first_picture]] - `defines` [EXTRACTED]
- [[function_1]] - `references` [EXTRACTED]
- [[max_cells]] - `defines` [EXTRACTED]
- [[on_round]] - `defines` [EXTRACTED]
- [[picture_every]] - `defines` [EXTRACTED]
- [[surface.h]] - `contains` [EXTRACTED]
- [[tolerance_1]] - `defines` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_152