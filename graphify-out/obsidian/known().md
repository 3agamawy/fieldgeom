---
source_file: "tests/ray_test.cpp"
type: "code"
community: "Community 315"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_315
---

# known()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ray_test.cpp]] · [tests/ray_test.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/tests/ray_test.cpp:36)

```cpp
std::vector<Known> known() {
  return {
      {"box.stp",
       {20, 15.25, 6.35},
       27.0,
       [](const Vec3& p) {
         return box(p, {0, 0, 0}, {40, 30.5, 12.7});
       }},
      {"cylinder_seam.stp",
       {5, -3, 13},
       14.0,
       [](const Vec3& p) {
         const double r = std::hypot(p.x - 5.0, p.y + 3.0) - 7.5;
         const double h = std::abs(p.z - 13.0) - 11.0;
         return std::hypot(std::max(r, 0.0), std::max(h, 0.0)) + std::min(std::max(r, h), 0.0);
       }},
      {"sphere_seam.stp",
       {1, 2, 3},
       12.5,
       [](const Vec3& p) {
         return norm(p - Vec3{1, 2, 3}) - 12.5;
       }},
      {"torus.stp",
       {0, 0, 5},
       26.0,
       [](const Vec3& p) { return std::hypot(std::hypot(p.x, p.y) - 20.0, p.z - 5.0) - 6.0; }},
  };
}
```
<!-- context:end -->

## Connections
- [[Known]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[box()_2]] - `calls` [EXTRACTED]
- [[ray_test.cpp]] - `contains` [EXTRACTED]
- [[vector_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_315