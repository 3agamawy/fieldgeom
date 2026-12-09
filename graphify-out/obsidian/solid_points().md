---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 320"
location: "L472"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# solid_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:472](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:472)

```cpp
// Query points for a solid: all over a box twice its size, and close to its faces, edges and
// vertices, down to a millionth of a millimetre.
inline std::vector<Vec3> solid_points(const brep::Model& m, const FaceCloud& cloud, Box3 box,
                                      std::mt19937_64& rng, int count) {
  std::vector<Vec3> out;
  const Vec3 centre = 0.5 * (box.lo + box.hi);
  const Vec3 half = box.hi - centre;
  const auto nudge = [&](Vec3 p) {
    const double size = std::pow(10.0, between(rng, -6.0, 0.5));
    return p + size * random_point(rng, 1.0);
  };
  for (int i = 0; i < count; ++i) {
    switch (i % 4) {
      case 0:
      case 1:
        out.push_back(centre + Vec3{2 * half.x * between(rng, -1, 1),
                                    2 * half.y * between(rng, -1, 1),
                                    2 * half.z * between(rng, -1, 1)});
        break;
      case 2:
        out.push_back(nudge(cloud.points[rng() % cloud.points.size()].point));
        break;
      default:
        out.push_back(m.vertices.empty() ? centre
                                         : nudge(m.vertices[rng() % m.vertices.size()].point));
        break;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceCloud]] - `references` [EXTRACTED]
- [[Model_27]] - `references` [EXTRACTED]
- [[TEST()_31]] - `calls` [INFERRED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[TEST()_30]] - `calls` [INFERRED]
- [[TEST()_32]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[expect_honest()]] - `calls` [INFERRED]
- [[mt19937_64_9]] - `references` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]
- [[vector_109]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320