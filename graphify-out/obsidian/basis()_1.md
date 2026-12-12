---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 28"
location: "L19"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# basis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcurvature.cpp]] · [src/brep/curvature.cpp:19](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp:19)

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
- [[brepcurvature.cpp]] - `contains` [EXTRACTED]
- [[cross()_4]] - `calls` [INFERRED]
- [[curvature()_1]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28