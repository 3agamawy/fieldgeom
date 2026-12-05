---
source_file: "tests/scene_support.h"
type: "code"
community: "Community 111"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# changes_sign_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:208](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:208)

```cpp
// Does the plain field take both signs within `radius` of q? Walks downhill from q until the
// field is clearly negative, then uphill until it is clearly positive. Stepping straight back
// along the surface normal would not do: at the tip of a sharp cone that leaves the solid.
inline bool changes_sign_near(const Graph& g, NodeId root, Vec3 q, double radius) {
  const auto f = [&](Vec3 x) { return plain_field(g, root, x); };
  const double step = radius / 16;
  const double e = step / 8;
  for (const double want : {-1.0, 1.0}) {
    Vec3 x = q;
    bool found = false;
    for (int i = 0; i < 16 && !found; ++i) {
      const Vec3 slope{f(x + Vec3{e, 0, 0}) - f(x - Vec3{e, 0, 0}),
                       f(x + Vec3{0, e, 0}) - f(x - Vec3{0, e, 0}),
                       f(x + Vec3{0, 0, e}) - f(x - Vec3{0, 0, e})};
      const double length = norm(slope);
      if (!(length > 0.0)) {
        break;
      }
      x = x + (want * step / length) * slope;
      found = want * f(x) > 1e-3 * step;
    }
    if (!found) {
      return false;
    }
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_2]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111