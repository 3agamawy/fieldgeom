---
source_file: "src/core/vec.cpp"
type: "code"
community: "Community 243"
location: "L9"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_243
---

# any_perpendicular()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[vec.cpp]] · [src/core/vec.cpp:9](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/vec.cpp:9)

```cpp
Vec3 any_perpendicular(Vec3 d) {
  const double ax = std::fabs(d.x);
  const double ay = std::fabs(d.y);
  const double az = std::fabs(d.z);
  // Cross with the coordinate axis that d is least aligned with.
  Vec3 e{1.0, 0.0, 0.0};
  if (ay < ax && ay <= az) {
    e = {0.0, 1.0, 0.0};
  } else if (az < ax && az < ay) {
    e = {0.0, 0.0, 1.0};
  }
  const Vec3 c = cross(d, e);
  const double n = norm(c);
  if (!(n > 0.0) || !std::isfinite(n)) return {1.0, 0.0, 0.0};
  return c / n;
}
```
<!-- context:end -->

## Connections
- [[dot-frame()_3]] - `calls` [INFERRED]
- [[dot-surface()_4]] - `calls` [INFERRED]
- [[Readercurve_at()]] - `calls` [INFERRED]
- [[Readerswept()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[cylinder_at()]] - `calls` [INFERRED]
- [[from_axis()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]
- [[own_frame()]] - `calls` [INFERRED]
- [[random_frame()_1]] - `calls` [INFERRED]
- [[read_edge()]] - `calls` [INFERRED]
- [[read_swept()]] - `calls` [INFERRED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[vec.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_243