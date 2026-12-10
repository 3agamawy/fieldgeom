---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 330"
location: "L261"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_330
---

# random_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:261](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:261)

```cpp
// A primitive of a random kind with sizes of a few millimetres, placed at random near the origin.
inline NodeId random_part(Graph& g, std::mt19937_64& rng, const SceneOptions& options) {
  const auto size = [&] { return between(rng, 1.0, 4.0); };
  NodeId id;
  switch (rng() % (options.planes ? 7 : 6)) {
    case 0:
      id = g.add(Kind::Sphere, {}, {size()});
      break;
    case 1:
      id = g.add(Kind::Box, {}, {size(), size(), size()});
      break;
    case 2:
      id = g.add(Kind::Cylinder, {}, {size(), size()});
      break;
    case 3:
      id = g.add(Kind::Capsule, {}, {0.5 * size(), size()});
      break;
    case 4:
      id = g.add(Kind::Cone, {}, {size(), rng() % 3 == 0 ? 0.0 : size(), size()});
      break;
    case 5: {
      const double ring = size();
      id = g.add(Kind::Torus, {}, {ring, between(rng, 0.2, 0.8) * ring});
      break;
    }
    default:
      id = g.add(
          Kind::Plane, {},
          {between(rng, -1, 1), between(rng, -1, 1), between(rng, 0.2, 1), between(rng, -1, 1)});
      break;
  }
  if (options.scales && rng() % 4 == 0) {
    id = g.add(Kind::Scale, {id}, {between(rng, 0.5, 1.5)});
  }
  if (rng() % 3 == 0) {
    const Vec3 t = random_point(rng, 1.5);
    return g.add(Kind::Transform, {id}, {t.x, t.y, t.z});
  }
  const Frame3 f = random_frame(rng, 1.5);
  return g.add(Kind::Transform, {id},
               {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z, f.y.x, f.y.y, f.y.z, f.z.x,
                f.z.y, f.z.z});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[SceneOptions]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[between()]] - `calls` [INFERRED]
- [[mt19937_64_10]] - `references` [EXTRACTED]
- [[random_frame()_2]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[random_tree()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_330