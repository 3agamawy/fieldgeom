---
source_file: "tests/brep_support.h"
type: "code"
community: "B-rep Topology Types"
location: "L228"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# to_boundary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:228](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:228)

```cpp
// The distance from q to the face's own loops, taken as chains of straight pieces.
inline double to_boundary(const brep::Model& m, const brep::Face& face, Vec3 q,
                          int per_edge = 400) {
  double best = std::numeric_limits<double>::infinity();
  for (const brep::Loop& loop : face.loops) {
    const std::vector<Vec3> pts = loop_points(m, loop, per_edge);
    for (std::size_t i = 0; i < pts.size(); ++i) {
      const Vec3 a = pts[i];
      const Vec3 ab = pts[(i + 1) % pts.size()] - a;
      const double len2 = dot(ab, ab);
      const double t = len2 > 0.0 ? std::clamp(dot(q - a, ab) / len2, 0.0, 1.0) : 0.0;
      best = std::min(best, norm(a + t * ab - q));
    }
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[Face]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[TEST()_7]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[loop_points()]] - `calls` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types