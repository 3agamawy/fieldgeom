---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 301"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# SurfaceTimes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::SurfaceTimes` · in [[surface.h]] · [include/fieldgeom/mesh/surface.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:45)

```cpp
// Where the time of a drawing went, in seconds of the clock. Waiting for the field's answers is
// counted in the step that asked, and once more on its own in `field`.
struct SurfaceTimes {
  double grow = 0.0;       // refining the octree until no cell can hide anything
  double crossings = 0.0;  // where the surface crosses the edges of the cells
  double corners = 0.0;    // a corner in each cell
  double triangles = 0.0;  // making the triangles
  double check = 0.0;      // probing them
  double write = 0.0;      // writing them out and cutting them where faces meet
  double field = 0.0;      // of all the above, waiting for the field
  int rounds = 0;          // of checking and splitting
};
```
<!-- context:end -->

## Connections
- [[Surface_2]] - `references` [EXTRACTED]
- [[check_3]] - `defines` [EXTRACTED]
- [[corners_3]] - `defines` [EXTRACTED]
- [[crossings]] - `defines` [EXTRACTED]
- [[field_2]] - `defines` [EXTRACTED]
- [[grow_1]] - `defines` [EXTRACTED]
- [[rounds]] - `defines` [EXTRACTED]
- [[surface.h]] - `contains` [EXTRACTED]
- [[triangles_2]] - `defines` [EXTRACTED]
- [[write]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301