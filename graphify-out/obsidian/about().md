---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 293"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# about()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:83)

```cpp
// A turn about the line through the origin along the unit vector n, and then a move by `shift`.
Frame3 about(Vec3 n, double angle, Vec3 shift) {
  const double c = std::cos(angle);
  const double s = std::sin(angle);
  const auto turned = [&](Vec3 v) { return c * v + s * cross(n, v) + ((1.0 - c) * dot(n, v)) * n; };
  return {shift, turned({1, 0, 0}), turned({0, 1, 0}), turned({0, 0, 1})};
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[design()_1]] - `calls` [EXTRACTED]
- [[onto_itself()]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293