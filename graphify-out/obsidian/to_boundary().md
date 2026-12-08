---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 169"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# to_boundary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:282](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:282)

```cpp
// The distance from q to the face's own loops, taken as chains of straight pieces.
inline double to_boundary(const LoopPoints& loops, Vec3 q) {
  double best = std::numeric_limits<double>::infinity();
  for (const std::vector<Vec3>& pts : loops) {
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
- [[Face_9]] - `references` [EXTRACTED]
- [[LoopPoints]] - `references` [EXTRACTED]
- [[Model_5]] - `references` [EXTRACTED]
- [[TEST()_19]] - `calls` [INFERRED]
- [[TEST()_29]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[face_loops()]] - `calls` [EXTRACTED]
- [[to_boundary()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169