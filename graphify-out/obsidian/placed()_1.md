---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 207"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:33)

```cpp
// `at` is the solid's own frame in the world, `box` the solid's box in that frame.
inline Placed placed(const View& view, const Frame3& at, const Box3& box) {
  Placed o{};
  o.view = view;
  const Vec3 axes[3] = {at.x, at.y, at.z};
  const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
  const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
  double far = norm(at.origin);
  for (int i = 0; i < 3; ++i) {
    o.turn[3 * i] = axes[i].x;
    o.turn[3 * i + 1] = axes[i].y;
    o.turn[3 * i + 2] = axes[i].z;
    o.move[i] = 0.0 - dot(axes[i], at.origin);
    o.lo[i] = lo[i];
    o.hi[i] = hi[i];
    far += std::max(std::fabs(lo[i]), std::fabs(hi[i]));
  }
  o.still = at == Frame3{} ? 1 : 0;
  // Rounding, and axes that are not quite at right angles, at ten times the size of it all.
  o.more =
      o.still != 0 ? 0.0F : static_cast<float>(10.0 * far * (orthonormality_error(at) + 4e-16));
  return o;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]
- [[orthonormality_error()]] - `calls` [INFERRED]
- [[placed()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207