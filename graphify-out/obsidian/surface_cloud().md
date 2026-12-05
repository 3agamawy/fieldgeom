---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 102"
location: "L152"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_102
---

# surface_cloud()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:152](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:152)

```cpp
inline SurfaceCloud surface_cloud(const Graph& g, NodeId root, int n, double plane_reach = 14.0) {
  SurfaceCloud cloud;
  cloud.grown = has_kind(g, root, Kind::Offset);
  const double step = 1e-6;
  for (const Placed& part : placed_primitives(g, root)) {
    std::vector<Patch> parts = patches({part.shape, part.k, 0.0});
    if (part.shape == Shape::Plane) {
      // dot(nrm, q) = d: a square in the plane around its point nearest the origin.
      const Vec3 nrm{part.k[0], part.k[1], part.k[2]};
      const Vec3 unit = nrm / norm(nrm);
      const Vec3 u = any_perpendicular(unit);
      const Vec3 v = cross(unit, u);
      const Vec3 foot = (part.k[3] / dot(nrm, nrm)) * nrm;
      parts.push_back(
          rect(foot - plane_reach * u - plane_reach * v, 2 * plane_reach * u, 2 * plane_reach * v));
    }
    for (const Patch& patch : parts) {
      for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
          const Vec3 q = patch.at(i / static_cast<double>(n), j / static_cast<double>(n));
          // The primitive's own normal there, from its plain kernel.
          const auto f = [&](Vec3 at) { return plain_value(part.shape, part.k, at); };
          const double h = 1e-5;
          Vec3 normal{f(q + Vec3{h, 0, 0}) - f(q - Vec3{h, 0, 0}),
                      f(q + Vec3{0, h, 0}) - f(q - Vec3{0, h, 0}),
                      f(q + Vec3{0, 0, h}) - f(q - Vec3{0, 0, h})};
          const double length = norm(normal);
          if (!(length > 0.0)) {
            continue;
          }
          const Vec3 world = to_world(part.frame, part.scale * q);
          const Vec3 out_dir = rotate(part.frame, normal / length);
          const double before = plain_field(g, root, world - step * out_dir);
          const double after = plain_field(g, root, world + step * out_dir);
          if ((before < -1e-9 && after > 1e-9) || (before > 1e-9 && after < -1e-9)) {
            cloud.points.push_back(world);
          }
        }
      }
      cloud.cover =
          std::max(cloud.cover, 0.5 * part.scale * std::hypot(patch.lu / n, patch.lv / n));
    }
  }
  return cloud;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[SurfaceCloud]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[cross()_1]] - `calls` [INFERRED]
- [[dot()_1]] - `calls` [INFERRED]
- [[has_kind()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[patches()]] - `calls` [INFERRED]
- [[placed_primitives()]] - `calls` [EXTRACTED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[plain_value()]] - `calls` [EXTRACTED]
- [[rect()]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [INFERRED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[to_world()_2]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_102