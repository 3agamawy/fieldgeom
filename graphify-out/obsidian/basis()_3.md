---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# basis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:15)

```cpp
// Two directions of length 1, square to n and to each other.
void basis(const Vec3& n, Vec3& a, Vec3& b) {
  const Vec3 other =
      std::abs(n.x) <= std::abs(n.y) && std::abs(n.x) <= std::abs(n.z)
          ? Vec3{1.0, 0.0, 0.0}
          : (std::abs(n.y) <= std::abs(n.z) ? Vec3{0.0, 1.0, 0.0} : Vec3{0.0, 0.0, 1.0});
  a = cross(n, other);
  a = a / norm(a);
  b = cross(n, a);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curvature()_2]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[plane()_1]] - `calls` [EXTRACTED]
- [[querycurvature.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56