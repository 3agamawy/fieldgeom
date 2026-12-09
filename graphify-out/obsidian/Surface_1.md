---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 121"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# Surface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::mesh::Surface` · in [[surface.h]] · [include/fieldgeom/mesh/surface.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h:34)

```cpp
struct Surface {
  // One entry per corner. Where surfaces meet in a crease each has corners of its own there, so
  // that light falls on both sides of the crease as it should.
  std::vector<Vec3> points;
  std::vector<Vec3> normals;             // unit vectors, out of the material
  std::vector<std::uint32_t> patch;      // an index into `patches`
  std::vector<eval::PatchId> patches;    // the surfaces that are drawn, each once
  std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise from outside
  // The last `suspect` triangles have a probed point that is not known to be within the
  // tolerance.
  std::uint64_t suspect = 0;

  double tolerance = 0.0;      // the one that was used, mm
  double smallest_cell = 0.0;  // mm. A wall or a gap thinner than this can be missing
  std::uint64_t probed = 0;    // different points of the drawn surface that were probed
  // The largest distance from a probed point to the true surface, as an upper bound, mm. Points
  // for which the engine gives no upper bound are not in it, and are counted.
  double farthest = 0.0;
  std::uint64_t no_bound = 0;
  std::uint64_t open = 0;  // places left out because the side of a point is not known
  bool limited = false;    // the octree reached max_cells
  std::string note;        // when there are no triangles: why
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[farthest]] - `defines` [EXTRACTED]
- [[limited]] - `defines` [EXTRACTED]
- [[no_bound]] - `defines` [EXTRACTED]
- [[normals]] - `defines` [EXTRACTED]
- [[note_1]] - `defines` [EXTRACTED]
- [[open_2]] - `defines` [EXTRACTED]
- [[patch_3]] - `defines` [EXTRACTED]
- [[patches_1]] - `defines` [EXTRACTED]
- [[points_3]] - `defines` [EXTRACTED]
- [[probed]] - `defines` [EXTRACTED]
- [[smallest_cell]] - `defines` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]
- [[surface.h]] - `contains` [EXTRACTED]
- [[suspect]] - `defines` [EXTRACTED]
- [[tolerance]] - `defines` [EXTRACTED]
- [[triangles_1]] - `defines` [EXTRACTED]
- [[uint32_t_80]] - `references` [EXTRACTED]
- [[uint64_t_4]] - `references` [EXTRACTED]
- [[vector_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121