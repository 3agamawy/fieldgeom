---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# distance_to_triangle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:79)

```cpp
double distance_to_triangle(Vec3 p, Vec3 a, Vec3 b, Vec3 c) {
  const auto to_side = [&](Vec3 u, Vec3 v) {
    const Vec3 d = v - u;
    const double l2 = dot(d, d);
    const double t = l2 > 0 ? std::clamp(dot(p - u, d) / l2, 0.0, 1.0) : 0.0;
    return norm(p - u - t * d);
  };
  double best = std::min({to_side(a, b), to_side(b, c), to_side(c, a)});
  const Vec3 n = cross(b - a, c - a);
  const double area = norm(n);
  if (area > 0 && dot(cross(b - a, p - a), n) >= 0 && dot(cross(c - b, p - b), n) >= 0 &&
      dot(cross(a - c, p - c), n) >= 0) {
    best = std::min(best, std::abs(dot(p - a, n)) / area);
  }
  return best;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[farthest_true_point()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46