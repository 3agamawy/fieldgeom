---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 154"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# Frame3

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Frame3` · in [[vec.h]] · [include/fieldgeom/core/vec.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h:34)

```cpp
// A right-handed orthonormal frame. It doubles as a rigid transform: the motion that carries the
// world frame onto this frame, p -> origin + p.x * x + p.y * y + p.z * z.
struct Frame3 {
  Vec3 origin{};
  Vec3 x{1.0, 0.0, 0.0};
  Vec3 y{0.0, 1.0, 0.0};
  Vec3 z{0.0, 0.0, 1.0};
  friend constexpr bool operator==(const Frame3&, const Frame3&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-face()_3]] - `references` [EXTRACTED]
- [[dot-frame()_1]] - `references` [EXTRACTED]
- [[dot-frame()_2]] - `references` [EXTRACTED]
- [[Arc]] - `references` [EXTRACTED]
- [[Counter]] - `references` [EXTRACTED]
- [[Curve]] - `references` [EXTRACTED]
- [[Fingerprint]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[Readerframe()]] - `references` [EXTRACTED]
- [[Readerplacement_frame()]] - `references` [EXTRACTED]
- [[SliceRequest]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_24]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add_conic()]] - `references` [EXTRACTED]
- [[add_hyperbola()]] - `references` [EXTRACTED]
- [[add_parabola()]] - `references` [EXTRACTED]
- [[any_place()]] - `references` [EXTRACTED]
- [[code_of()_1]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[compose()]] - `references` [EXTRACTED]
- [[frame_of()]] - `references` [EXTRACTED]
- [[from_frame()]] - `references` [EXTRACTED]
- [[in_frame()]] - `references` [EXTRACTED]
- [[inverse()]] - `references` [EXTRACTED]
- [[local()]] - `references` [EXTRACTED]
- [[make_frame()]] - `references` [EXTRACTED]
- [[make_stretch()_1]] - `references` [EXTRACTED]
- [[origin]] - `defines` [EXTRACTED]
- [[orthonormality_error()]] - `references` [EXTRACTED]
- [[own_frame()]] - `references` [EXTRACTED]
- [[place()]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[random_frame()]] - `references` [EXTRACTED]
- [[random_frame()_2]] - `references` [EXTRACTED]
- [[random_frame()_1]] - `references` [EXTRACTED]
- [[rotate()]] - `references` [EXTRACTED]
- [[to_frame()]] - `references` [EXTRACTED]
- [[to_local()]] - `references` [EXTRACTED]
- [[to_world()_1]] - `references` [EXTRACTED]
- [[turn()]] - `references` [EXTRACTED]
- [[turned()]] - `references` [EXTRACTED]
- [[vec.h]] - `contains` [EXTRACTED]
- [[world_to_frame()]] - `references` [EXTRACTED]
- [[x_6]] - `defines` [EXTRACTED]
- [[y_4]] - `defines` [EXTRACTED]
- [[z_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154