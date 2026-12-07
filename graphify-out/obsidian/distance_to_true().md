---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# distance_to_true()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:55)

```cpp
// An upper bound of the distance from p to the true surface: the engine's certified distance, at
// p or at a point it is led to from there. Where nothing is certified (two faces coincide, or the
// point is on an edge): one point that is certainly inside and one that is certainly outside,
// both within `reach`.
double distance_to_true(const fg::compile::Program& program, Vec3 p, double reach) {
  Vec3 q = p;
  for (int step = 0; step < 8; ++step) {
    const fg::eval::Sample s = fg::query::probe(program, q);
    if (s.status == fg::eval::Status::Certified) {
      return norm(p - q) + std::abs(s.value) + s.error_bound;
    }
    q = q - s.value * s.gradient;
  }
  std::mt19937_64 rng(1);
  std::normal_distribution<double> any;
  bool inside = false;
  bool outside = false;
  for (int k = 0; k < 64 && !(inside && outside); ++k) {
    const Vec3 d{any(rng), any(rng), any(rng)};
    const fg::eval::Sample s = fg::query::probe(program, q + (0.999 * reach / norm(d)) * d);
    inside = inside || s.value < -s.error_bound;
    outside = outside || s.value > s.error_bound;
  }
  return inside && outside ? norm(p - q) + reach : std::numeric_limits<double>::infinity();
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[farthest_drawn_point()]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46